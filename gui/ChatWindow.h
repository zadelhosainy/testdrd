#pragma once

#include <QWidget>

class QListWidget;
class QLineEdit;
class QPushButton;
class ChatClient;

class ChatWindow : public QWidget {
    Q_OBJECT

public:
    explicit ChatWindow(ChatClient *client, QWidget *parent = nullptr);
    void displayMessage(const QString &msg);

private slots:
    void onSendClicked();

private:
    QListWidget *messagesList;
    QListWidget *usersList;
    QLineEdit *messageEdit;
    QPushButton *sendButton;
    ChatClient *client;
};
