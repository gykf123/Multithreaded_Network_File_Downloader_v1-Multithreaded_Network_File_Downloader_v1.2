#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>

#include "DownloadManager.h"

int main(int argc, char *argv[])
{
    qputenv("QT_IM_MODULE", QByteArray("qtvirtualkeyboard"));

    QGuiApplication app(argc, argv);

    QQmlApplicationEngine engine;

    DownloadManager manager;
    engine.rootContext()->setContextProperty("downloadManager", &manager);

    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);
    engine.loadFromModule("mainwindow", "Main");

    return app.exec();
}
