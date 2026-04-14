#include "LoginWindow.h"
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include "ChatWindow.h"
#include "ChatWindow.h"
#include "RegisterWindow.h"

extern ChatWindow *globalChatWindow;

LoginWindow::LoginWindow(ChatClient* client, QWidget *parent)
    : QWidget(parent), client(client), chatWindow(nullptr), registerWindow(nullptr)
{
    QVBoxLayout *layout = new QVBoxLayout(this);

    QLabel *title = new QLabel("Login");
    layout->addWidget(title);

    usernameInput = new QLineEdit();
    usernameInput->setPlaceholderText("Username");
    layout->addWidget(usernameInput);

    passwordInput = new QLineEdit();
    passwordInput->setPlaceholderText("Password");
    passwordInput->setEchoMode(QLineEdit::Password);
    layout->addWidget(passwordInput);

    loginButton = new QPushButton("Login");
    layout->addWidget(loginButton);

    registerButton = new QPushButton("Register");
    layout->addWidget(registerButton);

    connect(loginButton, &QPushButton::clicked,
            this, &LoginWindow::handleLogin);

    connect(registerButton, &QPushButton::clicked, [this]() {
    if (!registerWindow) {
        registerWindow = new RegisterWindow();
    }
    registerWindow->show();
});
}


void LoginWindow::handleLogin() {
    QString username = usernameInput->text();
    QString password = passwordInput->text();

    if (username.isEmpty() || password.isEmpty()) {
        QMessageBox::warning(this, "Error", "Fill all fields");
        return;
    }

    if (!chatWindow) {
        chatWindow = new ChatWindow(client);
        globalChatWindow = chatWindow;
    }
    client->send("LOGIN:" + username.toStdString());

    chatWindow->show();
    this->hide();
}
