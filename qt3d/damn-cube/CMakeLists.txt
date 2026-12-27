cmake_minimum_required(VERSION 3.16)

project(DamnCube LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(Qt6 REQUIRED COMPONENTS
    Quick
    Quick3D
)

qt_standard_project_setup()

qt_add_executable(damn-cube
    src/c++/damn-cube/main.cpp
)

qt_add_qml_module(damn-cube
    URI DamnCube
    VERSION 1.0

    QML_FILES
        src/qml/Main.qml
        src/qml/DamnCube.qml
        src/qml/Base.qml
        src/qml/Ground.qml

    SOURCES
        src/c++/damn-cube/render_constants.h
        src/c++/damn-cube/qml_registrations.h
)

target_link_libraries(damn-cube PRIVATE
    Qt6::Quick
    Qt6::Quick3D
)

target_include_directories(damn-cube PRIVATE src/c++ src/c++/damn-cube)
