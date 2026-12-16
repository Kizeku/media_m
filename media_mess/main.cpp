#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include "udp_work.h"
#include "tcp_inf_work.h"

// Приложение серверной части

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    QQmlApplicationEngine engine;

    udp_work udpWorker;
    tcp_inf_work tcpWorker;
    engine.rootContext()->setContextProperty(QStringLiteral("udpWorker"), &udpWorker);
    engine.rootContext()->setContextProperty(QStringLiteral("tcpWorker"), &tcpWorker);
    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);
    engine.loadFromModule("media_mess", "Main");

    return QCoreApplication::exec();
}
