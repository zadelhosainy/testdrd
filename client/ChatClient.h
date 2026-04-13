#pragma once

#include <boost/asio.hpp>
#include <string>
#include <functional>

using boost::asio::ip::tcp;

class ChatClient {
public:
    ChatClient(boost::asio::io_context& io);

    void connect(const std::string& host, int port);
    void send(const std::string& message);

    std::function<void(const std::string&)> onMessage;

private:
    void read();

    tcp::socket socket_;
    boost::asio::streambuf buffer_;
};
