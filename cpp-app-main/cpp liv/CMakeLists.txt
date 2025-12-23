cmake_minimum_required(VERSION 3.16)

project(cpp_livraison VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC OFF)

find_package(Qt6 COMPONENTS Widgets Sql REQUIRED)

add_executable(delivery_app
    main.cpp
    mainwindow.cpp
    database.cpp
    colis.cpp
    petit_colis.cpp
    colis_moyen.cpp
    gros_colis.cpp
    mainwindow.ui
)

target_link_libraries(delivery_app PRIVATE Qt6::Widgets Qt6::Sql)
