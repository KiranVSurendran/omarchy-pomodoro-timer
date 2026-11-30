#include "backend.h"

#include <QDBusConnection>
#include <QDBusMessage>
#include <QDBusPendingCallWatcher>
#include <QVariantMap>

Backend::Backend(QObject *parent) : QObject(parent) {
    m_timer.setInterval(1000);
    connect(&m_timer, &QTimer::timeout, this, &Backend::tick);
}

QString Backend::clock() const {
    return QStringLiteral("%1:%2").arg(m_remaining / 60, 2, 10, QLatin1Char('0'))
        .arg(m_remaining % 60, 2, 10, QLatin1Char('0'));
}

void Backend::toggle() {
    m_running = !m_running;
    if (m_running) m_timer.start(); else m_timer.stop();
    emit changed();
}

void Backend::reset() {
    m_timer.stop();
    m_running = false;
    m_remaining = m_duration;
    emit changed();
}

void Backend::setSession(const QString &name, int minutes) {
    m_timer.stop();
    m_running = false;
    m_session = name;
    m_duration = minutes * 60;
    m_remaining = m_duration;
    emit changed();
}

void Backend::selectSession(const QString &name) {
    if (name == "Focus") setSession(name, 25);
    else if (name == "Short break") setSession(name, 5);
    else if (name == "Long break") setSession(name, 15);
}

void Backend::tick() {
    if (m_remaining > 0) --m_remaining;
    if (m_remaining == 0) {
        m_timer.stop();
        m_running = false;
        if (m_session == "Focus") {
            ++m_completed;
            notifyFocusBreak();
        }
        emit finished();
    }
    emit changed();
}

void Backend::notifyFocusBreak() {
    const auto bus = QDBusConnection::sessionBus();
    if (!bus.isConnected()) {
        emit notificationFailed(tr("Desktop notifications are unavailable. Take a water and screen break."));
        return;
    }

    QDBusMessage message = QDBusMessage::createMethodCall(
        QStringLiteral("org.freedesktop.Notifications"),
        QStringLiteral("/org/freedesktop/Notifications"),
        QStringLiteral("org.freedesktop.Notifications"), QStringLiteral("Notify"));
    message << QStringLiteral("Pomo") << uint(0) << QStringLiteral("pomo")
            << tr("Focus round complete")
            << tr("Water break: have a drink. Screen break: look away and stretch a little.")
            << QStringList() << QVariantMap() << 8000;

    auto *watcher = new QDBusPendingCallWatcher(bus.asyncCall(message), this);
    connect(watcher, &QDBusPendingCallWatcher::finished, this,
            [this](QDBusPendingCallWatcher *call) {
        if (call->isError())
            emit notificationFailed(tr("Desktop notification failed: %1").arg(call->error().message()));
        call->deleteLater();
    });
}
