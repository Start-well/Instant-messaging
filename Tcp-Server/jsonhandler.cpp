#include "jsonhandler.h"

// 初始化静态常量
const QString JsonHandler::KEY_TYPE    = "type";
const QString JsonHandler::KEY_NAME    = "name";
const QString JsonHandler::KEY_CONTENT = "content";
const QString JsonHandler::KEY_USERS   = "users";

const QString JsonHandler::TYPE_MSG       = "msg";
const QString JsonHandler::TYPE_USER_LIST = "user_list";

JsonHandler::JsonHandler() {}

// 生成聊天消息
QByteArray JsonHandler::makeMessage(const QString &name, const QString &content)
{
    QJsonObject json;
    json[KEY_TYPE]    = TYPE_MSG;
    json[KEY_NAME]    = name;
    json[KEY_CONTENT] = content;

    return QJsonDocument(json).toJson(QJsonDocument::Compact); // 使用紧凑格式节省流量
}

// 生成用户列表
QByteArray JsonHandler::makeUserList(const QStringList &users)
{
    QJsonObject json;
    json[KEY_TYPE] = TYPE_USER_LIST;

    QJsonArray array;
    for(const QString &u : users) {
        array.append(u);
    }
    json[KEY_USERS] = array;

    return QJsonDocument(json).toJson(QJsonDocument::Compact);
}

// 解析数据
QJsonObject JsonHandler::parseData(const QByteArray &data)
{
    QJsonDocument doc = QJsonDocument::fromJson(data);
    if(doc.isNull() || !doc.isObject()) {
        return QJsonObject(); // 返回空对象表示解析失败
    }
    return doc.object();
}

// 获取类型
QString JsonHandler::getType(const QJsonObject &json)
{
    return json.value(KEY_TYPE).toString();
}
