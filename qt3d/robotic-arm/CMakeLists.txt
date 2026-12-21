cmake_minimum_required(VERSION 3.16)

project(RoboticArm LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(Qt6 REQUIRED COMPONENTS
    Quick
    Quick3D
)

qt_standard_project_setup()

qt_add_executable(robotic-arm
    main.cpp
)

qt_add_qml_module(robotic-arm
    URI RoboticArm
    VERSION 1.0

    QML_FILES
        Main.qml
        RoboticArm.qml
        Base.qml

    SOURCES
)

target_link_libraries(robotic-arm PRIVATE
    Qt6::Quick
    Qt6::Quick3D
)