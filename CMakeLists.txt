cmake_minimum_required(VERSION 3.16)

project(RostelecomShapes LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Sql)

add_executable(RostelecomShapes
    main.cpp
    mainwindow.h
    mainwindow.cpp
    shapes.h
    shapes.cpp
    connection.h
    connection.cpp
    database.h
    database.cpp
    shapedelegate.h
    shapedelegate.cpp
)

target_link_libraries(RostelecomShapes
    PRIVATE Qt6::Widgets Qt6::Sql
)
