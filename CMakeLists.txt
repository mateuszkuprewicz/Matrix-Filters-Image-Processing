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
        ImageProcessing/Controller/output_data.h
        ImageProcessing/Model/histogram.cpp
        ImageProcessing/Model/histogram.h
        ImageProcessing/Model/FilterRange/i_filter_region.h
        ImageProcessing/Model/FilterRange/round_brush_filter.cpp
        ImageProcessing/Model/FilterRange/round_brush_filter.h
        ImageProcessing/Model/FilterRange/whole_image_filter.cpp
        ImageProcessing/Model/FilterRange/whole_image_filter.h
        ImageProcessing/Model/MatrixFilter/abstract_matrix_filter.h
        ImageProcessing/Model/MatrixFilter/identity_matrix_filter.h
        ImageProcessing/Model/MatrixFilter/blur_matrix_filter.h
        ImageProcessing/Model/MatrixFilter/sharpening_matrix_filter.h
        ImageProcessing/Model/MatrixFilter/bas_relief_matrix_filter.h
        ImageProcessing/Model/MatrixFilter/edge_detection_matrix_filter.h
        ImageProcessing/Model/MatrixFilter/own_matrix_filter.h
        ImageProcessing/Controller/image_processing_facade.cpp
        ImageProcessing/Controller/image_processing_facade.h
        ImageProcessing/Controller/Filters/filter.cpp
        ImageProcessing/Controller/Filters/filter.h
        consts.h
)
target_link_libraries(ImageFilters
        Qt::Core
        Qt::Gui
        Qt::Widgets
)

