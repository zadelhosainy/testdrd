#include "ChatWindow.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QListWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QMessageBox>
#include "../client/ChatClient.h"

ChatWindow::ChatWindow(ChatClient *client, QWidget *parent)
    : QWidget(parent), client(client)
{
    messagesList = new QListWidget(this);
    usersList = new QListWidget(this);

    messageEdit = new QLineEdit(this);
    messageEdit->setPlaceholderText("Type a message...");

    sendButton = new QPushButton("Send", this);

    QHBoxLayout *bottomLayout = new QHBoxLayout;
    bottomLayout->addWidget(messageEdit);
    bottomLayout->addWidget(sendButton);

    QVBoxLayout *leftLayout = new QVBoxLayout;
    leftLayout->addWidget(messagesList);
    leftLayout->addLayout(bottomLayout);

    QHBoxLayout *mainLayout = new QHBoxLayout;
    mainLayout->addLayout(leftLayout, 3);
    mainLayout->addWidget(usersList, 1);

    setLayout(mainLayout);

    connect(sendButton, &QPushButton::clicked,
            this, &ChatWindow::onSendClicked);

    usersList->addItem("Online users");
    usersList->addItem("User 1");
    usersList->addItem("User 2");
}

void ChatWindow::onSendClicked()
{
    QString text = messageEdit->text();

    if (text.isEmpty()) {
        QMessageBox::warning(this, "Error", "Message cannot be empty");
        return;
    }

    messagesList->addItem("Me: " + text);

    if (client) {
        client->send("CHAT:" + text.toStdString());
    }

    messageEdit->clear();
}

void ChatWindow::displayMessage(const QString &msg)
{
    messagesList->addItem(msg);
}
