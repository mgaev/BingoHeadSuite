cmake_minimum_required(VERSION 3.16)
project(AudioToolApp)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(AudioToolApp
    src/main.cpp
    src/mainwindow.h
    src/mainwindow.cpp
)

target_link_libraries(AudioToolApp
    Qt6::Widgets
)
