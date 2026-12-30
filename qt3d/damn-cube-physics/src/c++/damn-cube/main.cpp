#include <QGuiApplication>
#include <QQmlApplicationEngine>

#include <Jolt/Jolt.h>
#include <Jolt/RegisterTypes.h>
#include <Jolt/Core/Factory.h>
#include <Jolt/Core/TempAllocator.h>
#include <Jolt/Core/JobSystemThreadPool.h>
#include <Jolt/Physics/PhysicsSystem.h>

#include <damn-cube/core/logger/logger.h>

auto init_jolt() {
    JPH::RegisterDefaultAllocator();
    JPH::Factory::sInstance = new JPH::Factory();
    JPH::RegisterTypes();

    spdlog::info("Jolt initialized successfully");
}

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    init_logger();
    init_qt_message_handler();

    init_jolt();

    QQmlApplicationEngine engine;
    engine.loadFromModule("DamnCube", "Main");

    if (engine.rootObjects().isEmpty())
        return -1;

    return app.exec();
}