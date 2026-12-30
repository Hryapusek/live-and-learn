#include <damn-cube/core/logger/logger.h>

#include <QtLogging>
#include <QString>

#include <spdlog/spdlog.h>
#include <spdlog/sinks/stdout_color_sinks.h>

void init_logger()
{
    auto logger = spdlog::stdout_color_mt("damn-cube");

    logger->set_pattern("[%H:%M:%S.%e] [%^%l%$] %v");
    logger->set_level(spdlog::level::trace);

    spdlog::set_default_logger(logger);
    spdlog::trace("ready steady go");
    spdlog::debug("ready steady go");
    spdlog::info("ready steady go");
    spdlog::warn("ready steady go");
    spdlog::error("ready steady go");
    spdlog::critical("ready steady go");
}

void init_qt_message_handler()
{
    qInstallMessageHandler(
        [](QtMsgType type,
           const QMessageLogContext& context,
           const QString& message)
        {
            const auto msg = message.toStdString();

            switch (type)
            {
                case QtDebugMsg:
                    spdlog::debug("{}", msg);
                    break;

                case QtInfoMsg:
                    spdlog::info("{}", msg);
                    break;

                case QtWarningMsg:
                    spdlog::warn("{}", msg);
                    break;

                case QtCriticalMsg:
                    spdlog::error("{}", msg);
                    break;

                case QtFatalMsg:
                    spdlog::critical("{}", msg);
                    spdlog::default_logger()->flush();
                    break;
            }
        });
}
