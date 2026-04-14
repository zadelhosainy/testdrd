#include "MessageHandler.h"
#include <iostream>


void MessageHandler::handleMessage(const std::string& msg) {
    std::cout << "Received from server: " << msg << std::endl;

    if (onChatMessage) {
        onChatMessage(msg);
    }
}
