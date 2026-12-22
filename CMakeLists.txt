cmake_minimum_required(VERSION 3.16)
project(inventaris LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)  # otomatis proses signal & slot (Q_OBJECT)
set(CMAKE_AUTOUIC ON)  # otomatis ubah mainwindow.ui jadi ui_mainwindow.h

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(inventaris
    main.cpp
    data.cpp
    berkas.cpp
    mainwindow.cpp
    data.h
    berkas.h
    mainwindow.h
    mainwindow.ui
)

target_link_libraries(inventaris PRIVATE Qt6::Widgets)
