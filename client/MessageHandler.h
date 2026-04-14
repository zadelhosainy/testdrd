#pragma once

#include <string>
#include <functional>

class MessageHandler {
public:
    void handleMessage(const std::string& msg);

    std::function<void(const std::string&)> onChatMessage;
};
