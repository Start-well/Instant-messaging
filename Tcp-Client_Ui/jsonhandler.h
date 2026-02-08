#ifndef JSONHANDLER_H
#define JSONHANDLER_H

#include <QObject>
#include <QJsonObject>
#include <QJsonDocument>
#include <QJsonArray>
#include <QByteArray>
#include <QStringList>

class JsonHandler
{
public:
    JsonHandler();

    // --- 1. 打包方法 (把 C++ 数据变成 JSON 字节流) ---
    // 生成聊天消息包
    static QByteArray makeMessage(const QString &name, const QString &content);
    // 生成用户列表包
    static QByteArray makeUserList(const QStringList &users);

    // --- 2. 解析方法 (辅助解析) ---
    // 把字节流转成 Json 对象
    static QJsonObject parseData(const QByteArray &data);
    // 快速获取包的类型 (是 msg 还是 user_list ?)
    static QString getType(const QJsonObject &json);

    // --- 3. 键名常量 (防止写错字符串) ---
    // 使用静态常量，修改协议时只改这里
    static const QString KEY_TYPE;
    static const QString KEY_NAME;
    static const QString KEY_CONTENT;
    static const QString KEY_USERS;

    // 协议的值
    static const QString TYPE_MSG;
    static const QString TYPE_USER_LIST;
};

#endif // JSONHANDLER_H
