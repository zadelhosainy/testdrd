#include "../client/MessageHandler.h"
#include <QApplication>
#include "../client/ChatClient.h"
#include "LoginWindow.h"
#include <thread>
#include "ChatWindow.h"

ChatWindow *globalChatWindow = nullptr;

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    MessageHandler handler;
    boost::asio::io_context io;
    ChatClient client(io);

   // client.connect("127.0.0.1", 12345);
    
    client.onMessage = [&](const std::string& msg) {
    handler.handleMessage(msg);
};

    handler.onChatMessage = [&](const std::string& msg) {
    if (globalChatWindow) {
        globalChatWindow->displayMessage(QString::fromStdString(msg));
    }
};

    std::thread t([&io]() {
        io.run();
    });

    LoginWindow window(&client);
    window.show();

    int result = app.exec();

    t.join();
    return result;
}
