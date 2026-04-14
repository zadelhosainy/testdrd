#pragma once

#include "../client/ChatClient.h"
#include <QWidget>
class ChatWindow;
class RegisterWindow;
class QPushButton;
class QLineEdit;
class QPushButton;

class LoginWindow : public QWidget {
    Q_OBJECT

public:
   LoginWindow(ChatClient* client, QWidget *parent = nullptr);

private:
    QLineEdit *usernameInput;
    QLineEdit *passwordInput;
    QPushButton *loginButton;
    ChatClient* client;
    ChatWindow *chatWindow;
    QPushButton *registerButton;
    RegisterWindow *registerWindow;

private slots:
    void handleLogin();
};
