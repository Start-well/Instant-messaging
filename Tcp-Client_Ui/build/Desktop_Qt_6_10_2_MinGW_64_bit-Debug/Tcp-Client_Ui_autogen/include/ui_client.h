/********************************************************************************
** Form generated from reading UI file 'client.ui'
**
** Created by: Qt User Interface Compiler version 6.10.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CLIENT_H
#define UI_CLIENT_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_Client
{
public:
    QHBoxLayout *horizontalLayout_2;
    QWidget *widget;
    QVBoxLayout *verticalLayout;
    QTextEdit *textEdit;
    QTextEdit *inputEdit;
    QHBoxLayout *horizontalLayout;
    QLabel *label;
    QSpacerItem *horizontalSpacer;
    QPushButton *sendBtn;
    QGroupBox *groupBox;
    QVBoxLayout *verticalLayout_2;
    QListWidget *listWidget;

    void setupUi(QWidget *Client)
    {
        if (Client->objectName().isEmpty())
            Client->setObjectName("Client");
        Client->resize(995, 625);
        Client->setStyleSheet(QString::fromUtf8("/* 1. \344\270\273\350\203\214\346\231\257\350\256\276\347\275\256 */\n"
"QWidget#Client {\n"
"    background-color: #2c3e50; /* \346\267\261\350\223\235\347\201\260\350\211\262\345\272\225\350\211\262 */\n"
"}\n"
"\n"
"/* 2. \350\201\212\345\244\251\350\256\260\345\275\225\346\230\276\347\244\272\345\214\272 (textEdit) */\n"
"QTextEdit#textEdit {\n"
"    background-color: #ffffff;\n"
"    border: 1px solid #dcdcdc;\n"
"    border-radius: 8px;\n"
"    padding: 10px;\n"
"    font-family: \"Microsoft YaHei\";\n"
"    font-size: 14px;\n"
"    color: #333333;\n"
"    line-height: 1.5;\n"
"}\n"
"\n"
"/* 3. \345\234\250\347\272\277\344\272\272\346\225\260\345\210\227\350\241\250 (listWidget) */\n"
"QListWidget#listWidget {\n"
"    background-color: rgba(255, 255, 255, 0.1); /* \345\215\212\351\200\217\346\230\216\350\203\214\346\231\257 */\n"
"    border: 1px solid rgba(255, 255, 255, 0.2);\n"
"    border-radius: 8px;\n"
"    color: #ecf0f1;\n"
"    padding: 5px;\n"
"    outline: none;\n"
"}\n"
"\n"
"QListWidget#lis"
                        "tWidget::item {\n"
"    padding: 8px;\n"
"    border-bottom: 1px solid rgba(255, 255, 255, 0.05);\n"
"}\n"
"\n"
"QListWidget#listWidget::item:selected {\n"
"    background-color: #3498db;\n"
"    border-radius: 4px;\n"
"}\n"
"\n"
"/* 4. \344\270\213\346\226\271\346\266\210\346\201\257\350\276\223\345\205\245\346\241\206 (inputEdit) */\n"
"QTextEdit#inputEdit {\n"
"    background-color: #ffffff;\n"
"    border: 2px solid #3498db; /* \347\252\201\345\207\272\346\230\276\347\244\272\350\276\223\345\205\245\345\214\272 */\n"
"    border-radius: 8px;\n"
"    padding: 5px;\n"
"    font-size: 14px;\n"
"    color: #2c3e50;\n"
"}\n"
"\n"
"/* 5. \345\217\221\351\200\201\346\214\211\351\222\256 (sendBtn) */\n"
"QPushButton#sendBtn {\n"
"    background-color: #3498db;\n"
"    color: white;\n"
"    border: none;\n"
"    border-radius: 5px;\n"
"    padding: 8px 20px;\n"
"    font-weight: bold;\n"
"    min-width: 80px;\n"
"}\n"
"\n"
"QPushButton#sendBtn:hover {\n"
"    background-color: #2980b9; /* \346\202\254\345\201\234\345"
                        "\217\230\346\267\261 */\n"
"}\n"
"\n"
"QPushButton#sendBtn:pressed {\n"
"    background-color: #1c5980; /* \346\214\211\344\270\213\346\225\210\346\236\234 */\n"
"}\n"
"\n"
"/* 6. \345\234\250\347\272\277\344\272\272\346\225\260\346\240\207\347\255\276 (label) */\n"
"QLabel#label {\n"
"    color: #ecf0f1;\n"
"    font-weight: bold;\n"
"    font-size: 13px;\n"
"    margin-bottom: 5px;\n"
"}\n"
"\n"
"/* 7. \346\273\232\345\212\250\346\235\241\347\276\216\345\214\226 (\351\222\210\345\257\271 textEdit \345\222\214 listWidget) */\n"
"QScrollBar:vertical {\n"
"    width: 10px;\n"
"    background: transparent;\n"
"}\n"
"\n"
"QScrollBar::handle:vertical {\n"
"    background: #bdc3c7;\n"
"    border-radius: 5px;\n"
"    min-height: 20px;\n"
"}\n"
"\n"
"QScrollBar::handle:vertical:hover {\n"
"    background: #95a5a6;\n"
"}\n"
"\n"
"QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical {\n"
"    height: 0px;\n"
"}\n"
"QGroupBox {\n"
"    border: none;\n"
"    margin-top: 20px; /* \344\270\272\346\240\207\351\242\230"
                        "\347\225\231\345\207\272\347\251\272\351\227\264 */\n"
"}\n"
"QGroupBox::title {\n"
"    color: #ecf0f1;\n"
"    subcontrol-origin: margin;\n"
"    left: 10px;\n"
"}"));
        horizontalLayout_2 = new QHBoxLayout(Client);
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        widget = new QWidget(Client);
        widget->setObjectName("widget");
        verticalLayout = new QVBoxLayout(widget);
        verticalLayout->setObjectName("verticalLayout");
        textEdit = new QTextEdit(widget);
        textEdit->setObjectName("textEdit");

        verticalLayout->addWidget(textEdit);

        inputEdit = new QTextEdit(widget);
        inputEdit->setObjectName("inputEdit");
        inputEdit->setMinimumSize(QSize(0, 100));
        inputEdit->setMaximumSize(QSize(16777215, 100));

        verticalLayout->addWidget(inputEdit);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        label = new QLabel(widget);
        label->setObjectName("label");

        horizontalLayout->addWidget(label);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);

        sendBtn = new QPushButton(widget);
        sendBtn->setObjectName("sendBtn");

        horizontalLayout->addWidget(sendBtn);


        verticalLayout->addLayout(horizontalLayout);


        horizontalLayout_2->addWidget(widget);

        groupBox = new QGroupBox(Client);
        groupBox->setObjectName("groupBox");
        verticalLayout_2 = new QVBoxLayout(groupBox);
        verticalLayout_2->setObjectName("verticalLayout_2");
        listWidget = new QListWidget(groupBox);
        listWidget->setObjectName("listWidget");

        verticalLayout_2->addWidget(listWidget);


        horizontalLayout_2->addWidget(groupBox);

        horizontalLayout_2->setStretch(0, 4);
        horizontalLayout_2->setStretch(1, 1);

        retranslateUi(Client);

        QMetaObject::connectSlotsByName(Client);
    } // setupUi

    void retranslateUi(QWidget *Client)
    {
        Client->setWindowTitle(QCoreApplication::translate("Client", "Client", nullptr));
        label->setText(QCoreApplication::translate("Client", "\350\201\212\345\244\251\345\256\244", nullptr));
        sendBtn->setText(QCoreApplication::translate("Client", "\345\217\221\351\200\201", nullptr));
        groupBox->setTitle(QCoreApplication::translate("Client", "\345\234\250\347\272\277\344\272\272\346\225\260", nullptr));
    } // retranslateUi

};

namespace Ui {
    class Client: public Ui_Client {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CLIENT_H
