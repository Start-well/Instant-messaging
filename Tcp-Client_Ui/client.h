#ifndef CLIENT_H
#define CLIENT_H

#include <QWidget>
#include <QTcpSocket>
#include <QHostAddress>
#include <QDateTime>
#include <QDebug>

QT_BEGIN_NAMESPACE
namespace Ui { class Client; }
QT_END_NAMESPACE

class Client : public QWidget
{
    Q_OBJECT

public:
    explicit Client(QWidget *parent = nullptr);
    ~Client();

private slots:
    // --- 自动生成的按钮槽函数 ---
    void on_sendBtn_clicked();

    // --- 自定义网络槽函数 ---
    void onConnected();
    void onDisconnected();
    void onReadyRead();

private:
    Ui::Client *ui;
    QTcpSocket *m_socket;

    // isMyMessage: true表示是我发的(靠右)，false表示别人发的(靠左)
    void appendMessage(const QString &name, const QString &msg, bool isMyMessage);
};

#endif // CLIENT_H
