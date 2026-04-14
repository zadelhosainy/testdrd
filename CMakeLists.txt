cmake_minimum_required(VERSION 3.10)

project(ChatApp)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_AUTOMOC ON)

find_package(Qt5 REQUIRED COMPONENTS Widgets)

add_executable(chat_app
    gui/main.cpp
    gui/LoginWindow.cpp
    client/ChatClient.cpp
    client/MessageHandler.cpp
    gui/RegisterWindow.cpp
    gui/ChatWindow.cpp
)

target_link_libraries(chat_app
    Qt5::Widgets
    pthread
)

