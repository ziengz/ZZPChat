# ZZPChat

一个基于 **C++17 / Qt 6** 的全栈分布式即时通讯系统，涵盖网络编程、多线程、gRPC、MySQL、Redis、Qt 界面开发等技术的综合实践。

<p>
  <img alt="C++" src="https://img.shields.io/badge/C%2B%2B-17-blue">
  <img alt="Qt" src="https://img.shields.io/badge/Qt-6.5-41CD52">
  <img alt="Boost.Asio" src="https://img.shields.io/badge/Boost.Asio-1.87-orange">
  <img alt="gRPC" src="https://img.shields.io/badge/gRPC-1.x-244c5a">
  <img alt="MySQL" src="https://img.shields.io/badge/MySQL-8.x-4479A1">
  <img alt="Redis" src="https://img.shields.io/badge/Redis-7.x-DC382D">
  <img alt="License" src="https://img.shields.io/badge/License-MIT-yellow">
</p>

## 项目简介

这是一个仿微信风格的即时通讯项目。前端基于 Qt 实现登录注册、好友列表、气泡聊天窗口，通过 `QSS` 统一界面风格，基于 `Qt Network` 封装 HTTP 与 TCP 通信；后端采用分布式设计，拆分为网关服务、验证服务、状态服务、多个聊天服务与资源服务，服务之间通过 gRPC 通信。

- **GateServer**：对外提供 HTTP 服务，负责验证码、注册、重置密码、登录，登录时向状态服务查询可用聊天服并下发连接地址与 token。
- **VarifyServer**：Node.js 实现的 gRPC 验证码服务，验证码写入 Redis 并设置过期时间，通过 SMTP 发送邮件。
- **StatusServer**：gRPC 状态服务，负责 token 签发与校验，并按各聊天服在线人数做负载均衡。
- **ChatServer / ChatServer2**：基于 Boost.Asio 的 TCP 长连接服务，处理登录鉴权、好友申请、文本消息收发与跨服转发，支持心跳检测、单服/跨服踢人。
- **ResourceServer**：资源服务，基于 TCP 分片上传文件，支持按 md5 + 序号续传。
- **Client**：Qt 客户端，负责界面交互、HTTP 请求、聊天长连接与心跳。

项目在《恋恋风辰 C++ 聊天室》教程第一季的基础上完成，并补齐了教程第二季规划的心跳检测、踢人下线、跨服消息、资源服务断点续传等功能。

## 功能特性

| 模块 | 功能 | 状态 |
| --- | --- | --- |
| 账号 | 邮箱验证码注册、登录、重置密码、token 鉴权 | ✅ |
| 好友 | 按 uid / 用户名搜索、好友申请、申请列表、同意认证、好友列表 | ✅ |
| 聊天 | 私聊文本消息、请求/通知双通道、消息按 1024 字节自动分包合并 | ✅ |
| 会话 | 会话列表、文本聊天气泡、图片/文件气泡组件与拖拽插入 | ✅ |
| 在线 | 客户端 10s 心跳、服务端 20s 判定超时并周期清理、在线人数统计 | ✅ |
| 登录态 | 重复登录踢人：同服通知下线，跨服通过 gRPC 踢人 | ✅ |
| 路由 | Redis 记录 `uid -> 聊天服`，消息按目标用户所在服转发 | ✅ |
| 负载均衡 | StatusServer 按各服在线人数选择最少连接的聊天服 | ✅ |
| 资源 | 文件分片上传、md5 记录、断点续传（查询已传大小与序号） | ✅ 服务端 |
| 客户端 | 头像裁剪（圆形）、图片气泡、QSS 主题、界面模块化 | ✅ 部分 |
| 群聊 / 音视频 / 离线消息 | 预留消息类型与结构，尚未实现 | 🚧 |

## 系统架构

```mermaid
flowchart LR
    C[Qt 客户端]

    C -- HTTP --> G[GateServer<br/>10086]
    G -- gRPC --> V[VarifyServer<br/>50051]
    G -- gRPC --> S[StatusServer<br/>50052]
    G -- MySQL --> DB[(MySQL)]
    G -- Redis --> R[(Redis)]

    C -- TCP / JSON --> CS1[ChatServer<br/>8090]
    C -- TCP / JSON --> CS2[ChatServer2<br/>8091]
    CS1 <-- gRPC --> CS2
    CS1 -- gRPC --> S
    CS2 -- gRPC --> S
    CS1 --> DB
    CS2 --> DB
    CS1 --> R
    CS2 --> R

    C -- TCP / 分片 --> RS[ResourceServer<br/>9090]

    V -- SMTP --> M[邮件服务]
    V --> R
    S --> DB
    S --> R
```

### 服务与端口

| 服务 | 监听端口 | 协议 | 说明 |
| --- | --- | --- | --- |
| GateServer（源码目录 `GataServer`） | 10086 | HTTP | 注册、登录、重置密码、验证码 |
| VarifyServer | 50051 | gRPC | 验证码生成与邮件发送（Node.js） |
| StatusServer | 50052 | gRPC | token 签发校验、聊天服分配 |
| ChatServer（chatserver1） | 8090 / 50055 | TCP / gRPC | 聊天长连接 / 服务间调用 |
| ChatServer2（chatserver2） | 8091 / 50056 | TCP / gRPC | 聊天长连接 / 服务间调用 |
| ResourceServer | 9090 | TCP | 文件上传、断点续传 |
| MySQL | 3306 | — | 用户、好友、申请数据 |
| Redis | 6380（示例配置） | — | token、路由、在线数、分布式锁、验证码 |

> 端口均可在各服务的 `config.ini` 中修改，客户端通过 `Client/ZZPChat/config.ini` 的 `[GateServer]` 配置网关地址。

## 技术栈

| 层次 | 技术 |
| --- | --- |
| 客户端 | Qt 6.5（Widgets / Network）、qmake、QSS、信号槽、QJson、QTcpSocket |
| 服务端 | C++17、Boost.Asio / Beast、gRPC、protobuf、jsoncpp、hiredis、MySQL Connector/C++ |
| 验证服务 | Node.js、@grpc/grpc-js、ioredis、nodemailer、uuid |
| 存储 | MySQL（连接池 + DAO）、Redis（连接池 + 分布式锁） |
| 构建 | Visual Studio 2022（v143）、NuGet（Boost 1.87）、Qt Creator |

## 目录结构

```text
ZZPChat
├─ Client/ZZPChat/             Qt 客户端（ZZPChat.pro）
│  ├─ bin/                     编译输出与运行配置
│  ├─ res/ static/ style/      图片、静态资源、QSS
│  ├─ logindialog / registerdialog / resetdialog   登录注册
│  ├─ mainwindow / chatdialog / chatpage           主界面与聊天窗口
│  ├─ searchlist / applyfriend* / authenfriend     好友搜索与申请
│  ├─ bubbleframe / textbubble / picturebubble     气泡消息组件
│  ├─ httpmgr                  网关 HTTP 封装
│  ├─ tcpmgr                   聊天服务 TCP 封装
│  └─ filetcpmgr               资源服务 TCP 封装
├─ GataServer/                 网关服务（GataServer.sln）
├─ VarifyServer/               Node.js 验证码服务
│  ├─ server.js                gRPC 入口
│  ├─ redis.js / email.js      Redis 与邮件封装
│  └─ config.json              邮箱、MySQL、Redis 配置
├─ StatusServer/               状态服务（StatusServer.sln）
├─ ChatServer/                 聊天服 chatserver1（ChatServer.sln）
├─ ChatServer2/                聊天服 chatserver2（ChatServer.sln）
├─ ResourceServer/ResourceServer/  资源服务（ResourceServer.sln）
├─ LICENSE
└─ README.md
```

## 通信协议

### 1. 网关 HTTP 接口

| 方法 | 路径 | 说明 |
| --- | --- | --- |
| GET | `/get_test` | 连通性测试 |
| POST | `/get_varifycode` | 获取邮箱验证码 |
| POST | `/user_register` | 用户注册 |
| POST | `/reset_pwd` | 重置密码 |
| POST | `/user_login` | 登录，返回 uid、token、聊天服 host/port |

### 2. 聊天服 TCP 协议

采用 TLV 方式解决粘包：**6 字节包头（2 字节 msgid + 4 字节包体长度，网络字节序）+ JSON 包体**。

| msgid | 方向 | 说明 |
| --- | --- | --- |
| 1005 / 1006 | C ↔ S | 登录聊天服及回包 |
| 1007 / 1008 | C ↔ S | 搜索用户 |
| 1009 / 1010 / 1011 | C ↔ S | 好友申请、回包、通知 |
| 1013 / 1014 / 1015 | C ↔ S | 好友认证、回包、通知 |
| 1017 / 1018 / 1019 | C ↔ S | 文本消息请求、回包、通知 |
| 1021 | S → C | 被踢下线通知 |
| 1023 / 1024 | C ↔ S | 心跳及回包 |

### 3. gRPC 服务

```proto
service VarifyService {
  rpc GetVarifyCode (GetVarifyReq) returns (GetVarifyRsp);
}

service StatusService {
  rpc GetChatServer (GetChatServerReq) returns (GetChatServerRsp);
  rpc Login (LoginReq) returns (LoginRsp);
}

service ChatService {
  rpc NotifyAddFriend  (AddFriendReq)    returns (AddFriendRsp);
  rpc RplyAddFriend    (RplyFriendReq)   returns (RplyFriendRsp);
  rpc SendChatMsg      (SendChatMsgReq)  returns (SendChatMsgRsp);
  rpc NotifyAuthFriend (AuthFriendReq)   returns (AuthFriendRsp);
  rpc NotifyTextChatMsg(TextChatMsgReq)  returns (TextChatMsgRsp);
  rpc NotifyKickUser   (KickUserReq)     returns (KickUserRsp);
}
```

### 4. 资源服 TCP 协议

同样是 6 字节包头 + JSON 包体，文件内容以 base64 分片传输：

| msgid | 说明 |
| --- | --- |
| 1003 / 1004 | 上传文件分片及回包（`md5`、`seq`、`total_size`、`trans_size`、`last`、`data`） |
| 1005 / 1006 | 同步文件信息，返回已传大小与序号，用于断点续传 |

## 核心设计

1. **Asio 多线程模型**：按 CPU 核数创建 `io_context` 池，每个 `io_context` 独占线程，连接通过 `Session` 管理，异步 `async_read` / `async_write` 收发，智能指针保证回调期间对象存活。
2. **收发队列解耦**：`Session` 通过发送队列保证响应顺序，收到的消息投递到 `LogicSystem` 的逻辑队列，由独立逻辑线程消费，网络线程与业务线程分离，避免业务处理阻塞 IO。
3. **gRPC 连接池**：聊天服之间、聊天服与状态服之间复用连接池，支持跨服消息转发与踢人。
4. **MySQL 连接池 + DAO**：生产者消费者模式管理连接，定时保活并自动重连，`MysqlMgr` 单例对外提供业务接口。
5. **Redis 缓存与路由**：token、`uid -> 服务器名`、在线人数、验证码、用户基础信息均落 Redis，减少数据库压力。
6. **分布式锁**：`SET NX EX` 加锁、Lua 脚本校验持有者后释放，保证重复登录时踢人逻辑的原子性。
7. **心跳保活**：客户端每 10s 上报心跳，服务端超过 20s 未收到心跳即判定超时，并由 60s 定时器统一关闭、清理 `uid` 与会话映射。
8. **消息合并**：客户端把连续文本按不超过 1024 字节合并成一个 `text_array` 发送，减少小包数量。
9. **RAII 与现代化 C++**：`Defer` 伪闭包回收资源，单例、代理、生产者消费者等设计模式贯穿各服务。

## 环境依赖

| 依赖 | 版本 / 说明 |
| --- | --- |
| Visual Studio | 2022，v143 工具集，x64 |
| Boost | 1.87.0（NuGet，含 filesystem） |
| gRPC / protobuf | 需提供 `protoc` 与 `grpc_cpp_plugin` |
| MySQL Connector/C++ | 9.x（`mysqlcppconn-9-vs14.dll`） |
| hiredis / jsoncpp | 编译链接需包含对应库 |
| Qt | 6.5（Widgets、Network 模块） |
| Node.js | 18+，用于 VarifyServer |
| MySQL | 8.x，库名 `zzpchat` |
| Redis | 7.x（示例端口 6380，请按实际环境修改） |

数据库需包含 `user`、`friend`、`friend_apply` 三张表，字段与 `MysqlDao.cpp` 中的 SQL 对应。

## 编译与运行

### 1. 准备基础环境

```text
1. 启动 MySQL，创建数据库 zzpchat，导入 user / friend / friend_apply 表结构
2. 启动 Redis，记录端口与密码
3. 修改各服务 config.ini 中的 MySQL、Redis 地址与密码
```

### 2. 启动 VarifyServer

```bash
cd VarifyServer
npm install
# 编辑 config.json，填写自己的邮箱 SMTP 账号、授权码，以及 MySQL / Redis 地址
npm run server
```

启动成功后会监听 `0.0.0.0:50051`。

### 3. 编译并启动 C++ 服务

按以下顺序启动，保证服务依赖已就绪：

```text
StatusServer      -> 50052
ChatServer        -> 8090（gRPC 50055）
ChatServer2       -> 8091（gRPC 50056）
ResourceServer    -> 9090
GataServer        -> 10086（最后启动，供客户端访问）
```

每个服务用 VS 2022 打开对应 `.sln`，选择 `x64` 编译运行；`config.ini` 需与工作目录同级。

> `message.proto` 变更后需重新生成代码，可参考 `ChatServer/start.bat` 中的 `protoc` 与 `grpc_cpp_plugin` 调用方式。

### 4. 编译并启动客户端

1. Qt Creator 打开 `Client/ZZPChat/ZZPChat.pro`，选择 Qt 6.5 套件编译。
2. 确认 `Client/ZZPChat/config.ini`：

```ini
[GateServer]
host=localhost
port=10086
```

3. 运行 `bin/ZZPChat.exe`，注册账号后即可登录体验。

## 后续计划

- 图片 / 文件消息与资源服务的完整联调（客户端 `FileTcpMgr` 框架已就绪）
- 聊天记录落库、离线消息与未读数同步
- 头像上传至资源服务并在好友间同步
- 群聊、语音与视频通话
- 客户端断线重连与消息重发

## 参考

- 项目教程与设计思路：[secondtonone1/llfcchat](https://github.com/secondtonone1/llfcchat)
- 仓库地址：[https://github.com/ziengz/ZZPChat](https://github.com/ziengz/ZZPChat)

## License

[MIT](LICENSE) © 2025 ziengz
