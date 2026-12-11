#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QUrl>

#ifdef Q_OS_ANDROID
#include <QtCore/qglobal.h>
#define HX_ENTRY_POINT Q_DECL_EXPORT
#else
#define HX_ENTRY_POINT
#endif

extern "C" int hxync_init();

HX_ENTRY_POINT int main(int argc, char *argv[])
{
    hxync_init();

    QGuiApplication app(argc, argv);

    QQmlApplicationEngine engine;

    const QUrl url(QStringLiteral("qrc:/qt/qml/Hxync/qml/Main.qml"));
    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreated,
        &app,
        [url](QObject *obj, const QUrl &objUrl) {
            if (!obj && url == objUrl)
                QCoreApplication::exit(-1);
        },
        Qt::QueuedConnection);
    engine.load(url);

    return app.exec();
}
