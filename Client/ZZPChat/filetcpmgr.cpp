#include "filetcpmgr.h"


FileTcpMgr::FileTcpMgr(QObject* parent):QObject(parent),
    _host(""),_port(0),_b_recv_pending(false),_message_id(0),_message_len(0),_bytes_send(0)
{
    RegisterMetaType();
    QObject::connect(&_socket,&QTcpSocket::connected,this,[&]{
        qDebug()<<"Connection to server";
        emit sig_connection_success(true);
    });
    QObject::connect(&_socket,&QTcpSocket::readyRead,this,[&]{
        // 当有数据可读，读取所有数据
        // 读取所有数据并追加到缓冲区
        _buffer = _socket.readAll();
        QDataStream stream(&_buffer,QIODevice::ReadOnly);
        stream.setVersion(QDataStream::Qt_6_0);
        forever{
            // 先读取头部
            if(!_b_recv_pending){
                if(_buffer.size() < FILE_UPDATE_HEAD_LEN){
                    return; // 长度不够，等待接收更多
                }
                stream >> _message_id >> _message_len;
                // 把buffer包头部分剔除
                _buffer = _buffer.mid(FILE_UPDATE_HEAD_LEN);

                qDebug() << "message id : "<<_message_id << "message len : " << _message_len;

                if(_buffer.size() < _message_len){
                    _b_recv_pending = true;
                    return;
                }

                _b_recv_pending = false;
                // 读取消息体
                QByteArray data = _buffer.mid(0,_message_len);
                qDebug() << "receive body msg is " << data;

                _buffer = _buffer.mid(_message_len);
                handleMsg(ReqId(_message_id),_message_len,data);
            }
        }
    });

    QObject::connect(&_socket,QOverload<QAbstractSocket::SocketError>::of(&QTcpSocket::errorOccurred),[&](QAbstractSocket::SocketError socketError){
        Q_UNUSED(socketError);
        qDebug() << "Error : " << _socket.errorString();
    });

    QObject::connect(&_socket,&QTcpSocket::disconnected,this,[&]{
        qDebug() << "Disconnection from server.";
        emit sig_connection_close();
    });

    // 处理发送信号，用来发送数据
    QObject::connect(this,&FileTcpMgr::sig_send_data,this,&FileTcpMgr::slot_send_data);

    // 连接发送信号
    QObject::connect(&_socket, &QTcpSocket::bytesWritten, this, [this](qint64 bytes) {
        if (!_pending || _current_block.isEmpty()) {
            return;
        }

        _bytes_send += bytes;

        // 当前块还没完全写出，继续等待下一次 bytesWritten
        if (_bytes_send < _current_block.size()) {
            return;
        }

        // 当前块已经全部写出
        _current_block.clear();
        _bytes_send = 0;

        // 队列为空，说明没有待发送数据了
        if (_send_queue.isEmpty()) {
            _pending = false;
            return;
        }

        // 取出下一个包
        _current_block = _send_queue.dequeue();
        _bytes_send = 0;
        _pending = true;

        qint64 w = _socket.write(_current_block);
        qDebug() << "[TcpMgr] Dequeued and write() returned" << w;

        // 注意：QTcpSocket 通常 w == _current_block.size()
        // 如果 w < _current_block.size()，说明 Qt 没有完全接收，需要另外处理未接收部分
        // 但绝不能再根据 bytesWritten 去 mid 重复写
    });

    QObject::connect(this,&FileTcpMgr::sig_close,this,&FileTcpMgr::slot_tcp_close);
    // 注册消息
    initHandlers();
}

void FileTcpMgr::initHandlers(){
    // 接收上传头像回复
    _handlers.insert(ID_UPDATE_HEAD_ICON_RSP,[this](ReqId id,int len,QByteArray data){
        Q_UNUSED(len);
        qDebug() << "handle id is "<<id;

    });
}























