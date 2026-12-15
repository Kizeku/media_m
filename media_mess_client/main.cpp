#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include "udp_multimedia_work.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    QQmlApplicationEngine engine;

    udp_multimedia_work udpWorker;
    engine.rootContext()->setContextProperty(QStringLiteral("udpWorker"), &udpWorker);
    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);
    engine.loadFromModule("media_mess_client", "Main");

    return QCoreApplication::exec();
}
