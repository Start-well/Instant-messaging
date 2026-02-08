#include "client.h"
#include "ui_client.h"
#include "jsonhandler.h"
#include <QJsonObject>
#include <QJsonArray>
#include <QDebug>
#include <QDateTime> // 记得引入这个
Client::Client(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Client)
{
    ui->setupUi(this);

    // 1. 初始化 Socket
    m_socket = new QTcpSocket(this);

    // 2. 绑定信号
    connect(m_socket, &QTcpSocket::connected, this, &Client::onConnected);
    connect(m_socket, &QTcpSocket::disconnected, this, &Client::onDisconnected);
    connect(m_socket, &QTcpSocket::readyRead, this, &Client::onReadyRead);

    // 3. 自动连接本地 (如果你要连别人的电脑，改这里)
    m_socket->connectToHost("127.0.0.1", 8888);

    // 初始化界面
    ui->sendBtn->setEnabled(false);
    ui->textEdit->setReadOnly(true);
}

Client::~Client()
{
    delete ui;
}

// === [动作] 点击发送按钮 ===
void Client::on_sendBtn_clicked()
{
    //获取输入框里的文本
    QString msg = ui->inputEdit->toPlainText();
    if(msg.isEmpty()) return;
    //客户段与服务器是连接状态
    if(m_socket->state() == QAbstractSocket::ConnectedState) {
        // 注意：客户端发送目前还是发纯文本，让服务端去封装
        // 如果你想让架构更统一，这里也可以用 JsonHandler 打包，但服务端需要对应修改解析逻辑
        // 目前为了简单，我们保持只发送纯字符串
        m_socket->write(msg.toUtf8());
        // 【修改这里】在本地显示，标记为 true (是我发的)
        appendMessage("我", msg, true);
        // 清空输入框
        ui->inputEdit->clear();
    }
}

// === [事件] 连接成功 ===
void Client::onConnected()
{
    ui->textEdit->append(">>> 系统提示：成功连接到服务器！");
    ui->sendBtn->setEnabled(true);
}

// === [事件] 连接断开 ===
void Client::onDisconnected()
{
    ui->textEdit->append(">>> 系统提示：与服务器断开连接。");
    ui->sendBtn->setEnabled(false);
    ui->listWidget->clear(); // 断开时清空列表
}

// client.cpp
void Client::onReadyRead()
{
    // 使用循环处理粘包 (判断是否有换行符)
    while(m_socket->canReadLine()) {
        QByteArray data = m_socket->readLine().trimmed(); // 读取一行并去除空白

        // --- 调试: 看看收到了什么 ---
        //ui->textEdit->append("【调试】: " + QString::fromUtf8(data));

        QJsonObject root = JsonHandler::parseData(data);
        if(root.isEmpty()) continue;

        QString type = JsonHandler::getType(root);

        // === 1. 处理聊天消息 ===
        if(type == JsonHandler::TYPE_MSG) {
            QString name = root[JsonHandler::KEY_NAME].toString();
            QString content = root[JsonHandler::KEY_CONTENT].toString();

            // 进阶优化：如果是自己发的消息，把名字改成 "我"
            if(name.endsWith(":" + QString::number(m_socket->localPort()))) {
                name = "我";
            }
            // 这里演示全部当作"别人"处理
            appendMessage(name, content, false);
        }

        // === 2. 处理在线列表===
        else if(type == JsonHandler::TYPE_USER_LIST) {
            QJsonArray userArray = root[JsonHandler::KEY_USERS].toArray();

            ui->listWidget->clear();

            // 【关键】获取我自己的本地端口，用于身份识别
            quint16 myPort = m_socket->localPort();

            for(const QJsonValue &val : userArray) {
                QString userStr = val.toString().replace("::ffff:", ""); // 例如 "127.0.0.1:56789"

                // 判断逻辑：如果这个字符串以 ":我的端口" 结尾，那就是我
                if(userStr.endsWith(":" + QString::number(myPort))) {
                    userStr += " (我)";  // 给自己打个标签

                    // 甚至可以把这一行设为红色 (需要 QListWidgetItem)
                    QListWidgetItem *item = new QListWidgetItem(userStr);
                    item->setForeground(Qt::red); // 设为红色方便辨认
                    ui->listWidget->addItem(item);
                } else {
                    // 别人就正常显示
                    ui->listWidget->addItem(userStr);
                }
            }

            // 更新在线人数标题
            if(ui->groupBox) {
                ui->groupBox->setTitle(QString("在线人数: %1").arg(userArray.size()));
            }
        }
    }
}

void Client::appendMessage(const QString &name, const QString &msg, bool isMyMessage)
{
    QString timeStr = QDateTime::currentDateTime().toString("HH:mm:ss");
    QString html;

    if (isMyMessage) {
        // === 我发的消息 (靠右，绿色背景) ===
        html = QString(
                   "<div style='text-align:right; margin-bottom:5px;'>" // 整体容器靠右
                   "<span style='color:#888; font-size:10px;'>%1</span><br>" // 显示时间
                   "<span style='color:#333; font-weight:bold;'>%2 </span>" // 显示名字
                   "<span style='background-color:#95ec69; padding:6px 10px; color:black;'>" // 绿色气泡
                   "%3" // 消息内容
                   "</span>"
                   "</div>"
                   ).arg(timeStr).arg(name).arg(msg);
    } else {
        // === 别人发的消息 (靠左，白色/灰色背景) ===
        html = QString(
                   "<div style='text-align:left; margin-bottom:5px;'>" // 整体容器靠左
                   "<span style='color:#3498db; font-weight:bold;'>%2 </span>" // 名字(蓝色突出)
                   "<span style='color:#888; font-size:10px;'>%1</span><br>" // 时间
                   "<span style='background-color:#eeeeee; padding:6px 10px; color:black;'>" // 灰色气泡
                   "%3" // 消息内容
                   "</span>"
                   "</div>"
                   ).arg(timeStr).arg(name).arg(msg);
    }

    // 插入到 textEdit
    ui->textEdit->moveCursor(QTextCursor::End);
    ui->textEdit->insertHtml(html);
    ui->textEdit->append(""); // 插入一个空行，防止气泡粘在一起
}
