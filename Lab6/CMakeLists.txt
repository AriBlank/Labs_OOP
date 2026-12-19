cmake_minimum_required(VERSION 3.16)
project(Lab6 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_AUTOMOC ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets Network)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets Network)

function(add_qt_app name src)
    add_executable(${name} ${src})
    target_link_libraries(${name}
        Qt${QT_VERSION_MAJOR}::Widgets
        Qt${QT_VERSION_MAJOR}::Network)
endfunction()

add_qt_app(Lab6     lab6.cpp)
add_qt_app(Object2  object2.cpp)
add_qt_app(Object3  object3.cpp)