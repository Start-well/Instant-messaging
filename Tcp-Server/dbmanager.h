#ifndef DBMANAGER_H
#define DBMANAGER_H

#include <QObject>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QDateTime>
#include <QDebug>

class DBManager : public QObject
{
    Q_OBJECT
public:
    // 1. 获取单例实例（静态方法）
    static DBManager& instance() {
        static DBManager _instance;
        return _instance;
    }

    // 2. 初始化数据库连接
    bool connectToDB();

    // 3. 业务接口：存消息
    void saveMessage(const QString &user, const QString &msg);

    // 4. 业务接口：取历史记录
    QList<QString> getHistory(int limit = 20);
    //清理聊天历史数据
    void cleanOldMessages();

private:
    // 构造函数私有化，防止外部 new
    explicit DBManager(QObject *parent = nullptr);
    ~DBManager();

    QSqlDatabase m_db;
};

#endif // DBMANAGER_H
