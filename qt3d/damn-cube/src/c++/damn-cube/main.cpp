#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <damn-cube/core/logger/logger.h>

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    init_logger();
    init_qt_message_handler();

    QQmlApplicationEngine engine;
    engine.loadFromModule("DamnCube", "Main");

    if (engine.rootObjects().isEmpty())
        return -1;

    return app.exec();
}