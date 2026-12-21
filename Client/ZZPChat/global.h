
#ifndef GLOBAL_H
#define GLOBAL_H
#include <QWidget>
#include <functional>
#include "QStyle"
#include <QRegularExpression>
#include <mutex>
#include <memory>
#include <iostream>
#include <QNetworkReply>
#include <functional>
#include <QDir>
#include <QSettings>
#include <QCoreApplication>


//repolish用于刷新qss
extern std::function<void(QWidget*)> repolish;
extern std::function<QString(QString)> xorString;

//请求id
enum ReqId{
    ID_GET_VARIFY_CODE = 1001, //获取验证码
    ID_REG_USER = 1002, //注册用户
    ID_RESET_PWD = 1003, //重置密码
    ID_LOGIN_USER = 1004, //用户登录
    ID_CHAT_LOGIN = 1005, //登陆聊天服务器
    ID_CHAT_LOGIN_RSP= 1006, //登陆聊天服务器回包
    ID_SEARCH_USER_REQ = 1007, //用户搜索请求
    ID_SEARCH_USER_RSP = 1008, //搜索用户回包
    ID_ADD_FRIEND_REQ = 1009,  //添加好友申请
    ID_ADD_FRIEND_RSP = 1010, //申请添加好友回复
    ID_NOTIFY_ADD_FRIEND_REQ = 1011,  //通知用户添加好友申请
    ID_AUTH_FRIEND_REQ = 1013,  //认证好友请求
    ID_AUTH_FRIEND_RSP = 1014,  //认证好友回复
    ID_NOTIFY_AUTH_FRIEND_REQ = 1015, //通知用户认证好友申请
    ID_TEXT_CHAT_MSG_REQ  = 1017,  //文本聊天信息请求
    ID_TEXT_CHAT_MSG_RSP  = 1018,  //文本聊天信息回复
    ID_NOTIFY_TEXT_CHAT_MSG_REQ = 1019, //通知用户文本聊天信息
    ID_NOTIFY_OFF_LINE_REQ = 1021, //通知用户下线
    ID_HEART_BEAT_REQ = 1023,      //心跳请求
    ID_HEARTBEAT_RSP = 1024,       //心跳回复
    ID_UPDATE_HEAD_ICON_REQ = 1025,  // 上传头像请求
    ID_UPDATE_HEAD_ICON_RSP = 1026,  // 上传头像回复
    ID_DOWN_LOAD_FILE_REQ = 1027,  // 下载文件请求
    ID_DOWN_LOAD_FILE_RSP = 1028,  // 下载文件回复
    ID_IMG_CHAT_MSG_REQ = 1035,            //图片聊天消息请求
    ID_IMG_CHAT_MSG_RSP = 1036,           //图片聊天信息回复
    ID_IMG_CHAT_UPLOAD_REQ = 1037,        //上传聊天图片资源
    ID_IMG_CHAT_UPLOAD_RSP = 1038,        //上传聊天图片资源回复

    ID_NOTIFY_IMG_CHAT_MSG_REQ = 1039   //通知用户图片聊天信息


};

//错误码
enum ErrorCodes{
    SUCCESS = 0,
    ERR_JSON = 1,  //json解析失败
    ERR_NETWORK = 2, //网络错误
};

//模块号
enum Modules{
    REGISTERMOD = 0,       //注册模块
    RESETMOD = 1,          //重置密码模块
    LOGINMOD = 2,          //登录模块
};

enum TipErr{
    TIP_SUCCESS = 0,
    TIP_EMAIL_ERR = 1,
    TIP_PWD_ERR = 2,
    TIP_CONFIRM_ERR = 3,
    TIP_PWD_CONFIRM = 4,
    TIP_VARIFY_ERR = 5,
    TIP_USER_ERR = 6
};

const int tip_offset = 5;
//申请好友标签输入框最低长度
const int MIN_APPLY_LABEL_ED_LEN = 40;
const QString add_prefix = "添加标签：";
const int CHAT_COUNT_PRE_PAGE = 13;

enum MsgStatus{
    UN_READ = 0,  // 对反未读
    SEND_FAILED= 1, // 发送失败
    READED = 2, // 对方已读
    UN_UPLOAD= 3 //未上传成功
};

//聊天形式，私聊和群聊
enum class ChatFormType {
    PRIVATE = 0,
    GROUP = 1
};

//聊天消息类型，文本，图片，文件等
enum class ChatMsgType {
    TEXT = 0,
    PIC = 1,
    FILE = 2
};

//label状态
enum ClickLbState{
    Normal = 0,
    Selected = 1
};


struct ServerInfo{
    QString Host;
    QString Port;
    QString Token;
    int Uid;
};

//聊天界面几种模式
enum ChatUIMode{
    SearchMode,//搜索模式
    ChatMode,//聊天模式
    ContactMode,//联系模式
    SettingsMode,//设置模式
};

//自定义QListWidgeItem的几种类型
enum ListItemType{
    CHAT_USER_ITEM, //聊天用户
    CONTACT_USER_ITEM, //联系人用户
    SEARCH_USER_ITEM, //搜索到的用户
    ADD_USER_TIP_ITEM, //提示添加用户
    INVALID_ITEM,  //不可点击条目
    GROUP_TIP_ITEM, //分组提示条目
    LINE_ITEM,  //分割线
    APPLY_FRIEND_ITEM, //好友申请
};

//聊天角色
enum class ChatRole
{
    Self,
    Other
};

struct MsgInfo{
    QString msgFlag;//"text,image,file"
    QString content;//表示文件和图像的url,文本信息
    QPixmap pixmap;//文件和图片的缩略图
};

//可以省略拼写http请求地址 加上使用ini配置文件
extern QString gate_url_prefix;

const std::vector<QString>  strs ={"hello world !",
                             "nice to meet u",
                             "New year，new life",
                            "You have to love yourself",
                            "My love is written in the wind ever since the whole world is you"};

const std::vector<QString> heads = {
    ":/res/head_1.jpg",
    ":/res/head_2.jpg",
    ":/res/head_3.jpg",
    ":/res/head_4.jpg",
    ":/res/head_5.jpg"
};

const std::vector<QString> names = {
    "HanMeiMei",
    "Lily",
    "Ben",
    "Androw",
    "Max",
    "Summer",
    "Candy",
    "Hunter"
};

// TCP文件上传包头长度
#define FILE_UPDATE_HEAD_LEN 6
// TCP ID长度
#define FILE_UPDATE_ID_LEN 2
// TCP长度字段长度
#define FILE_UPDATE_LEN_LEN 4
// 最大文件长度
#define MAX_FILE_LEN 4096

struct DownloadInfo{
    QString _name;
    int _total_size;
    int _current_size;
    int _seq;
    QString _client_path;
};

#endif // GLOBAL_H
