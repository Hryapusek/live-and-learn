cmake_minimum_required(VERSION 3.16)

project(TerrainExplorer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(Qt6 6.5 REQUIRED COMPONENTS
    Quick
    Quick3D
)

qt_standard_project_setup(REQUIRES 6.5)

qt_add_executable(terrain-explorer
    main.cpp
)

qt_add_qml_module(terrain-explorer
    URI TerrainExplorer
    VERSION 1.0

    QML_FILES
        Main.qml

    SOURCES
        PlaneGeometry.hpp
        PlaneGeometry.cpp
)

target_link_libraries(terrain-explorer PRIVATE
    Qt6::Quick
    Qt6::Quick3D
)