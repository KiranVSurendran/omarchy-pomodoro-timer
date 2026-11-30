#include <QGuiApplication>
#include <QIcon>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QQuickStyle>
#include <QQuickWindow>
#include <QUrl>
#include "backend.h"
#include "theme.h"
#include "trayitem.h"

int main(int argc, char *argv[]) {
    QGuiApplication app(argc, argv);
    app.setApplicationName("pomo");
    app.setApplicationVersion("0.1.0");
    app.setDesktopFileName("pomo");
    app.setWindowIcon(QIcon::fromTheme("pomo"));
    QQuickStyle::setStyle("Material");
    Theme theme;
    Backend backend;
    TrayItem tray;
    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty("theme", &theme);
    engine.rootContext()->setContextProperty("backend", &backend);
    engine.load(QUrl("qrc:/Main.qml"));
    if (engine.rootObjects().isEmpty()) return 1;
    if (auto *window = qobject_cast<QQuickWindow *>(engine.rootObjects().constFirst())) {
        tray.setActivateHandler([window] {
            if (window->isVisible()) {
                window->hide();
            } else {
                window->show();
                window->raise();
                window->requestActivate();
            }
        });
    }
    return app.exec();
}
