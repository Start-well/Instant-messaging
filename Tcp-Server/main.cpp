#include "server.h"
#include <QApplication>
int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    Server server;
    qInfo() << "服务端主程序已启动，正在后台等待连接...";
    return a.exec();
}
