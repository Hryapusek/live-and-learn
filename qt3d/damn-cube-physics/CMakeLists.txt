cmake_minimum_required(VERSION 3.16)

project(DamnCube LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(Qt6 REQUIRED COMPONENTS
    Quick
    Quick3D
)

find_package(spdlog REQUIRED)
find_package(fmt REQUIRED)
find_package(Jolt REQUIRED)

qt_standard_project_setup()

qt_add_executable(damn-cube)

target_sources(damn-cube
    PRIVATE
        src/c++/damn-cube/main.cpp
)

qt_add_qml_module(damn-cube
    URI DamnCube
    VERSION 1.0

    QML_FILES
        src/qml/Main.qml
        src/qml/DamnCube.qml
        src/qml/Ground.qml

    SOURCES
        src/c++/damn-cube/core/game.h
        src/c++/damn-cube/render_constants.h
        src/c++/damn-cube/qml_registrations.h
        src/c++/damn-cube/core/cube/cube_state.h
        src/c++/damn-cube/core/cube/cube_control_input.h
        src/c++/damn-cube/core/cube/cube_control.h
        src/c++/damn-cube/core/cube/cube_input_handler.h 
        src/c++/damn-cube/core/cube/cube_control.cpp
        src/c++/damn-cube/core/logger/logger.cpp
        src/c++/damn-cube/core/game.cpp
        src/c++/damn-cube/physics/world.cpp
        src/c++/damn-cube/physics/physics_time_control.cpp
        src/c++/damn-cube/physics/interpolation.cpp
)

target_link_libraries(damn-cube PRIVATE
    Qt6::Quick
    Qt6::Quick3D
    spdlog::spdlog
    fmt::fmt
    Jolt::Jolt
)

target_include_directories(damn-cube PRIVATE
    src/c++
    src/c++/damn-cube # this might look weird, but otherwise qt wont detect the qml_registration.h file
)
