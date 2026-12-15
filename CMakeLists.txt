cmake_minimum_required(VERSION 4.3)
project(ImageFilters)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)


find_package(Qt6 COMPONENTS
        Core
        Gui
        Widgets
        REQUIRED)

add_executable(ImageFilters main.cpp
        View/main_window.cpp
        View/main_window.h
        View/image_window.cpp
        View/image_window.h)
target_link_libraries(ImageFilters
        Qt::Core
        Qt::Gui
        Qt::Widgets
)

