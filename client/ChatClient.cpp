#include "ChatClient.h"
#include <iostream>

ChatClient::ChatClient(boost::asio::io_context& io)
    : socket_(io) {}

void ChatClient::connect(const std::string& host, int port) {
    tcp::resolver resolver(socket_.get_executor());
    auto endpoints = resolver.resolve(host, std::to_string(port));

    boost::asio::async_connect(socket_, endpoints,
        [this](boost::system::error_code ec, tcp::endpoint) {
            if (!ec) {
                std::cout << "Connected\n";
                read();
            } else {
                std::cout << "Connection failed\n";
            }
        });
}

void ChatClient::send(const std::string& message) {
    std::string msg = message + "\n";

    boost::asio::async_write(socket_, boost::asio::buffer(msg),
        [](boost::system::error_code ec, std::size_t) {
            if (ec) {
                std::cout << "Send failed\n";
            }
        });
}

void ChatClient::read() {
    boost::asio::async_read_until(socket_, buffer_, '\n',
        [this](boost::system::error_code ec, std::size_t) {
            if (!ec) {
                std::istream is(&buffer_);
                std::string message;
                std::getline(is, message);

                if (onMessage) {
                    onMessage(message);
                }

                read(); // keep listening
            } else {
                std::cout << "Disconnected\n";
            }
        });
}
