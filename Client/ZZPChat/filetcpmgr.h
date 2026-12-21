#ifndef FILETCPMGR_H
#define FILETCPMGR_H
#include "singleton.h"
#include <QTcpSocket>
#include <functional>
#include <QMap>
#include <QQueue>
#include "global.h"

class FileTcpThread: public std::enable_shared_from_this<FileTcpThread>{
public:
    FileTcpThread();
    ~FileTcpThread();
private:
    QThread* _file_tcp_thread;
};


class FileTcpMgr:public singleton<FileTcpMgr>,public QObject
        ,public std::enable_shared_from_this<FileTcpMgr>
{
    Q_OBJECT
public:
    friend class singleton<FileTcpMgr>;
    ~FileTcpMgr();
    void SendData(ReqId id,QByteArray data);
    void closeConnection();
    void SendDownloadInfo(std::shared_ptr<DownloadInfo>download);
private:
    void initHandlers();
    void RegisterMetaType();
    void handleMsg(ReqId id,int len,QByteArray data);
    explicit FileTcpMgr(QObject* parent = nullptr);
private:
    QTcpSocket _socket;
    QString _host;
    uint16_t _port;
    QByteArray _buffer;
    bool _b_recv_pending;
    QMap<ReqId,std::function<void(ReqId,int len,QByteArray data)>>_handlers;
    // 发送队列
    QQueue<QByteArray> _send_queue;
    // 正在发送的包
    QByteArray _current_block;
    // 消息id
    qint16 _message_id;
    // 消息长度
    qint32 _message_len;
    // 已经发送字节数
    qint64 _bytes_send;
    // 是否正在发送
    bool _pending;
signals:
    void sig_close();
    void sig_connection_success(bool bsuccess);
    void sig_connection_close();
    void sig_send_data(ReqId id,QByteArray data);
public slots:
    void slot_send_data(ReqId id,QByteArray dataBytes);
    void slot_tcp_close();
    void slot_tcp_connect(std::shared_ptr<ServerInfo> si);

};

#endif // FILETCPMGR_H
