#ifndef SERVER_H
#define SERVER_H

#include <QObject>
#include <QTcpServer>
#include <QTcpSocket>
#include <QList>
#include <QDebug>


class Server : public QObject
{
    Q_OBJECT
public:
    explicit Server(QObject *parent = nullptr);
    //同步聊天内容
    void sendToAllChat(const QString &name, const QString &msg,QTcpSocket *excludeClient = nullptr);
    //同步在线名单
    void sendUserListToAll();
signals:

public slots:
    void onNewConnection();    // 有人进来了
    void onReadyRead();        // 有人说话了
    void onClientDisconnected();// 有人走了

private:
    QTcpServer *m_server;
    QList<QTcpSocket*> m_clients; // 【核心】在线用户列表

    // 辅助函数：把消息发给所有人
    void sendToAll(const QString &msg);
};

#endif // SERVER_H
