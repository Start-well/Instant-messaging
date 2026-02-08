#include "server.h"
#include "jsonhandler.h"
#include <QDebug>
#include "dbmanager.h"
Server::Server(QObject *parent) : QObject(parent)
{

    m_server = new QTcpServer(this);
    // 监听所有网卡的 8888 端口
    if(m_server->listen(QHostAddress::Any, 8888)) {
        qInfo() << ">>> 聊天室服务器启动成功，正在监听端口 8888...";
    } else {
        qCritical() << ">>> 服务器启动失败:" << m_server->errorString();
    }
    //检查有没有新连接
    connect(m_server, &QTcpServer::newConnection, this, &Server::onNewConnection);
    //DBManager copy = DBManager::instance();
    if (DBManager::instance().connectToDB()) {
        qInfo() << "数据库连接成功";
        DBManager::instance().cleanOldMessages();
        qInfo() << "已清理冗余的历史记录";
    } else {
        qDebug() << "数据库连接失败";
    }
}

// === [事件] 新用户连接 ===
void Server::onNewConnection()
{
    QTcpSocket *clientSocket = m_server->nextPendingConnection();
    m_clients.append(clientSocket);

    // 获取并清理 IP 地址 (去掉 IPv6 的 ::ffff: 前缀，让显示更干净)
    QString ip = clientSocket->peerAddress().toString().replace("::ffff:", "");
    QString clientName = QString("%1:%2").arg(ip).arg(clientSocket->peerPort());

    qInfo() << "新用户上线:" << clientName;

    // 1. 广播欢迎消息
    sendToAllChat("系统", "欢迎新用户 " + clientName + " 加入聊天室！");

    // 2. 刷新在线列表
    sendUserListToAll();

    // =========================================================
    // 3. 【新增】发送最近的 20 条历史记录给这位新用户
    // =========================================================
    // 获取历史记录 (假设返回格式为 "Name:Message")
    QList<QString> history = DBManager::instance().getHistory(20);

    for (const QString &record : history) {
        // 解析 Name 和 Message
        int splitIndex = record.indexOf(':');
        if (splitIndex != -1) {
            QString name = record.left(splitIndex);
            QString msg = record.mid(splitIndex + 1);

            // 使用 JsonHandler 打包，伪装成普通消息发过去
            QByteArray data = JsonHandler::makeMessage(name, msg);
            data.append("\n"); // 必须加换行符，对应客户端的解析规则

            // 定向发送 (只发给当前新连接的 socket)
            if (clientSocket->state() == QAbstractSocket::ConnectedState) {
                clientSocket->write(data);

                // 【防粘包关键】
                // 因为循环发送速度极快，20条消息可能会粘成一个大包
                // 等待上一条写入缓冲区后再发下一条，或者简单的延时
                clientSocket->waitForBytesWritten(10);
            }
        }
    }
    // =========================================================

    // 4. 绑定信号
    connect(clientSocket, &QTcpSocket::readyRead, this, &Server::onReadyRead);
    connect(clientSocket, &QTcpSocket::disconnected, this, &Server::onClientDisconnected);
}

// === [事件] 收到消息 ===
void Server::onReadyRead()
{
    QTcpSocket *senderSocket = qobject_cast<QTcpSocket*>(sender());
    if(!senderSocket) return;

    // 读取数据
    QByteArray rawData = senderSocket->readAll();
    QString msg = QString::fromUtf8(rawData).trimmed(); // 去掉可能的首尾空白
    if (msg.isEmpty()) return;

    // 获取发送者名字
    QString ip = senderSocket->peerAddress().toString().replace("::ffff:", "");
    QString senderName = QString("%1:%2").arg(ip).arg(senderSocket->peerPort());

    qInfo() << "收到消息 [" << senderName << "]:" << msg;

    // =========================================================
    // 1. 【新增】先存入数据库，再转发
    // =========================================================
    DBManager::instance().saveMessage(senderName, msg);
    // =========================================================

    // 2. 转发给所有人 (【修改这里】把发送者 senderSocket 传进去，让他别收到回声)
    sendToAllChat(senderName, msg, senderSocket);
}

// === [事件] 用户断开 ===
void Server::onClientDisconnected()
{
    QTcpSocket *clientSocket = qobject_cast<QTcpSocket*>(sender());
    if(clientSocket) {
        // 获取离开者的名字
        QString clientName = QString("%1:%2")
                                 .arg(clientSocket->peerAddress().toString())
                                 .arg(clientSocket->peerPort());

        // 1. 从列表中移除
        m_clients.removeOne(clientSocket);

        qInfo() << "用户离开:" << clientName;

        // 2. 【调用点 D】广播离开消息
        sendToAllChat("系统", "用户 " + clientName + " 离开了聊天室");

        // 3. 【调用点 E】人数变少了，再次刷新列表
        sendUserListToAll();

        // 4. 释放资源
        clientSocket->deleteLater();
    }
}

// === [核心功能] 发送聊天消息 (数据封装已移交给 JsonHandler) ===
void Server::sendToAllChat(const QString &name, const QString &msg,QTcpSocket *excludeClient)
{
    // 使用 JsonHandler 一键生成 JSON 字节流
    QByteArray data = JsonHandler::makeMessage(name, msg);
    data.append("\n");
    // 群发
    for(QTcpSocket *socket : m_clients) {
        // 【关键逻辑】只有当 socket 连接正常，且不是排除对象时，才发送
        if(socket->state() == QAbstractSocket::ConnectedState && socket != excludeClient) {
            socket->write(data);
        }
    }
}

// === [核心功能] 发送用户列表 (数据封装已移交给 JsonHandler) ===
void Server::sendUserListToAll()
{
    // 1. 准备好最新的名字列表
    QStringList userList;
    for(QTcpSocket *socket : m_clients) {
        QString name = QString("%1:%2")
        .arg(socket->peerAddress().toString())
            .arg(socket->peerPort());
        userList.append(name);
    }

    // 2. 使用 JsonHandler 一键生成列表数据包
    QByteArray data = JsonHandler::makeUserList(userList);
    // 【关键修改】在末尾加上回车换行符
    data.append("\n");
    // 3. 群发
    for(QTcpSocket *socket : m_clients) {
        if(socket->state() == QAbstractSocket::ConnectedState) {
            socket->write(data);
        }
    }
}
