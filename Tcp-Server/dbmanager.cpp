#include "DBManager.h"

DBManager::DBManager(QObject *parent) : QObject(parent) {}

DBManager::~DBManager() {
    if (m_db.isOpen()) {
        m_db.close();
    }
}

bool DBManager::  connectToDB() {
    // 检查默认连接是否已经有效（已添加且已打开）
    if (QSqlDatabase::database().isValid()) {
        m_db = QSqlDatabase::database();
    } else {
        m_db = QSqlDatabase::addDatabase("QSQLITE");
        m_db.setDatabaseName("chat_history.db"); // 数据库文件名
    }

    if (!m_db.open()) {
        qDebug() << "Error: Connection failed!" << m_db.lastError();
        return false;
    }

    // 建表（如果不存在）
    QSqlQuery query;
    QString sql = "CREATE TABLE IF NOT EXISTS chat_log ("
                  "id INTEGER PRIMARY KEY AUTOINCREMENT, "
                  "user_name TEXT, "
                  "content TEXT, "
                  "timestamp DATETIME)";
    if (!query.exec(sql)) {
        qDebug() << "Create table error:" << query.lastError();
        return false;
    }

    return true;
}

void DBManager::saveMessage(const QString &user, const QString &msg) {
    QSqlQuery query;
    query.prepare("INSERT INTO chat_log (user_name, content, timestamp) VALUES (:u, :c, :t)");
    query.bindValue(":u", user);
    query.bindValue(":c", msg);
    query.bindValue(":t", QDateTime::currentDateTime());

    if (!query.exec()) {
        qDebug() << "Insert error:" << query.lastError();
    }
}

QList<QString> DBManager::getHistory(int limit) {
    QList<QString> list;
    QSqlQuery query;
    // 这里的 SQL 逻辑：先倒序查最新的N条，结果是反的，后面再处理顺序
    query.prepare("SELECT user_name, content FROM chat_log ORDER BY id DESC LIMIT :lim");
    query.bindValue(":lim", limit);

    if (query.exec()) {
        while (query.next()) {
            QString str = query.value(0).toString() + ":" + query.value(1).toString();
            list.prepend(str); // prepend 插入到头部，就把倒序的数据正过来了
        }
    }
    return list;
}

void DBManager::cleanOldMessages() {
    QSqlQuery query;
    // 这是一个非常巧妙的 SQL 写法
    // 意思是：找出倒数第 100 条的 ID，然后把比它小的 ID 全删了
    query.exec("DELETE FROM chat_log WHERE id NOT IN "
               "(SELECT id FROM chat_log ORDER BY id DESC LIMIT 100)");//只保留100条
}


