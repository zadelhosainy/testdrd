#include <thread>
#include <boost/asio.hpp>
#include <iostream>
#include "ChatClient.h"

int main() {
    boost::asio::io_context io;

    ChatClient client(io);

    client.onMessage = [](const std::string& msg) {
        std::cout << "Received: " << msg << std::endl;
    };

    client.connect("127.0.0.1", 12345);

    std::thread t([&io]() {
        io.run();
    });

    while (true) {
        std::string msg;
        std::getline(std::cin, msg);
        client.send(msg);
    }

    t.join();
}
