#include "trayitem.h"

#include <QCoreApplication>
#include <QDBusConnection>
#include <QDBusInterface>
#include <QDBusMetaType>

QDBusArgument &operator<<(QDBusArgument &argument, const TrayPixmap &pixmap) {
    argument.beginStructure();
    argument << pixmap.width << pixmap.height << pixmap.data;
    argument.endStructure();
    return argument;
}

const QDBusArgument &operator>>(const QDBusArgument &argument, TrayPixmap &pixmap) {
    argument.beginStructure();
    argument >> pixmap.width >> pixmap.height >> pixmap.data;
    argument.endStructure();
    return argument;
}

QDBusArgument &operator<<(QDBusArgument &argument, const TrayToolTip &toolTip) {
    argument.beginStructure();
    argument << toolTip.iconName << toolTip.iconPixmap << toolTip.title << toolTip.description;
    argument.endStructure();
    return argument;
}

const QDBusArgument &operator>>(const QDBusArgument &argument, TrayToolTip &toolTip) {
    argument.beginStructure();
    argument >> toolTip.iconName >> toolTip.iconPixmap >> toolTip.title >> toolTip.description;
    argument.endStructure();
    return argument;
}

TrayItem::TrayItem(QObject *parent) : QObject(parent) {
    qDBusRegisterMetaType<TrayPixmap>();
    qDBusRegisterMetaType<TrayPixmapList>();
    qDBusRegisterMetaType<TrayToolTip>();

    auto bus = QDBusConnection::sessionBus();
    if (!bus.isConnected()) return;

    new TrayItemAdaptor(this);

    const QString service = QStringLiteral("org.kde.StatusNotifierItem-%1-1")
                                .arg(QCoreApplication::applicationPid());
    if (!bus.registerService(service)) return;
    if (!bus.registerObject("/StatusNotifierItem", this, QDBusConnection::ExportAdaptors)) return;

    QDBusInterface watcher("org.kde.StatusNotifierWatcher", "/StatusNotifierWatcher",
                           "org.kde.StatusNotifierWatcher", bus);
    if (watcher.isValid()) {
        watcher.call("RegisterStatusNotifierItem", service);
        m_registered = true;
    }
}

void TrayItem::activate() {
    if (m_activateHandler) m_activateHandler();
}

TrayItemAdaptor::TrayItemAdaptor(TrayItem *item) : QDBusAbstractAdaptor(item), m_item(item) {}

TrayToolTip TrayItemAdaptor::toolTip() const {
    return {QStringLiteral("pomo"), {}, QStringLiteral("Pomo"), QStringLiteral("Pomodoro focus timer")};
}

void TrayItemAdaptor::Activate(int, int) { m_item->activate(); }
void TrayItemAdaptor::SecondaryActivate(int, int) { m_item->activate(); }
void TrayItemAdaptor::ContextMenu(int, int) {}
void TrayItemAdaptor::Scroll(int, const QString &) {}
