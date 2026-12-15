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
        View/image_window.h
        ImageProcessing/input_data.h
        ImageProcessing/output_data.cpp
        ImageProcessing/output_data.h
        ImageProcessing/histogram.cpp
        ImageProcessing/histogram.h
        ImageProcessing/FilterRange/i_filter_application_range.h
        ImageProcessing/FilterRange/round_brush_filter.cpp
        ImageProcessing/FilterRange/round_brush_filter.h
        ImageProcessing/FilterRange/whole_image_filter.cpp
        ImageProcessing/FilterRange/whole_image_filter.h
        ImageProcessing/MatrixFilter/abstract_matrix_filter.h
)
target_link_libraries(ImageFilters
        Qt::Core
        Qt::Gui
        Qt::Widgets
)

