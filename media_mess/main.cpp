#include <QGuiApplication>
#include <QQmlApplicationEngine>

// Приложение серверной части

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    QQmlApplicationEngine engine;
    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);
    engine.loadFromModule("media_mess", "Main");

    return QCoreApplication::exec();
}
