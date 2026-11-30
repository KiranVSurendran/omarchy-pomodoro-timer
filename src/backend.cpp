#include "backend.h"

#include <QDBusConnection>
#include <QDBusMessage>
#include <QDBusPendingCallWatcher>
#include <QSettings>
#include <QVariantMap>
#include <algorithm>

Backend::Backend(QObject *parent) : QObject(parent) {
    m_timer.setInterval(250);
    connect(&m_timer, &QTimer::timeout, this, &Backend::tick);
    refreshDailyCount();
}

QString Backend::clock() const {
    return QStringLiteral("%1:%2").arg(m_remaining / 60, 2, 10, QLatin1Char('0'))
        .arg(m_remaining % 60, 2, 10, QLatin1Char('0'));
}

void Backend::toggle() {
    if (m_running) {
        const qint64 elapsed = m_elapsed.elapsed();
        m_remaining = std::max(0, m_startedRemaining - int(elapsed / 1000));
        m_running = false;
        m_timer.stop();
        m_elapsed.invalidate();
        if (elapsed >= qint64(m_startedRemaining) * 1000) {
            finishSession();
            return;
        }
    } else {
        refreshDailyCount();
        m_startedRemaining = m_remaining;
        m_elapsed.restart();
        m_running = true;
        m_timer.start();
    }
    emit changed();
}

void Backend::reset() {
    m_timer.stop();
    m_running = false;
    m_elapsed.invalidate();
    m_remaining = m_duration;
    emit changed();
}

void Backend::setSession(const QString &name, int minutes) {
    m_timer.stop();
    m_running = false;
    m_elapsed.invalidate();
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
    if (!m_running || !m_elapsed.isValid()) return;
    const qint64 elapsed = m_elapsed.elapsed();
    m_remaining = std::max(0, m_startedRemaining - int(elapsed / 1000));
    if (elapsed >= qint64(m_startedRemaining) * 1000) {
        finishSession();
        return;
    }
    emit changed();
}

void Backend::finishSession() {
    const QString completedSession = m_session;
    m_timer.stop();
    m_elapsed.invalidate();
    m_running = false;

    if (completedSession == "Focus") {
        refreshDailyCount();
        ++m_completed;
        QSettings settings(QStringLiteral("Omarchy"), QStringLiteral("Pomo"));
        settings.setValue(QStringLiteral("rounds/") + m_countDate.toString(Qt::ISODate), m_completed);
        notifyFocusBreak();
        if (m_completed % 4 == 0) setSession(QStringLiteral("Long break"), 15);
        else setSession(QStringLiteral("Short break"), 5);
    } else {
        notifyBreakComplete();
        setSession(QStringLiteral("Focus"), 25);
    }

    emit finished(completedSession);
}

void Backend::refreshDailyCount() {
    const QDate today = QDate::currentDate();
    if (today == m_countDate) return;
    m_countDate = today;
    QSettings settings(QStringLiteral("Omarchy"), QStringLiteral("Pomo"));
    m_completed = settings.value(QStringLiteral("rounds/") + today.toString(Qt::ISODate), 0).toInt();
}

void Backend::notifyFocusBreak() {
    const QString body = tr("Water break: have a drink. Screen break: look away and stretch a little.");
    const auto bus = QDBusConnection::sessionBus();
    if (!bus.isConnected()) {
        emit notificationFailed(tr("Desktop notifications are unavailable. %1").arg(body));
        return;
    }

    QDBusMessage message = QDBusMessage::createMethodCall(
        QStringLiteral("org.freedesktop.Notifications"),
        QStringLiteral("/org/freedesktop/Notifications"),
        QStringLiteral("org.freedesktop.Notifications"), QStringLiteral("Notify"));
    message << QStringLiteral("Pomo") << uint(0) << QStringLiteral("pomo")
            << tr("Focus round complete") << body
            << QStringList() << QVariantMap() << 8000;

    auto *watcher = new QDBusPendingCallWatcher(bus.asyncCall(message), this);
    connect(watcher, &QDBusPendingCallWatcher::finished, this,
            [this](QDBusPendingCallWatcher *call) {
        if (call->isError())
            emit notificationFailed(tr("Desktop notification failed: %1").arg(call->error().message()));
        call->deleteLater();
    });
}

void Backend::notifyBreakComplete() {
    const auto bus = QDBusConnection::sessionBus();
    if (!bus.isConnected()) {
        emit notificationFailed(tr("Desktop notifications are unavailable."));
        return;
    }

    QDBusMessage message = QDBusMessage::createMethodCall(
        QStringLiteral("org.freedesktop.Notifications"),
        QStringLiteral("/org/freedesktop/Notifications"),
        QStringLiteral("org.freedesktop.Notifications"), QStringLiteral("Notify"));
    message << QStringLiteral("Pomo") << uint(0) << QStringLiteral("pomo")
            << tr("Break complete")
            << tr("Your next focus session is ready when you are.")
            << QStringList() << QVariantMap() << 8000;

    auto *watcher = new QDBusPendingCallWatcher(bus.asyncCall(message), this);
    connect(watcher, &QDBusPendingCallWatcher::finished, this,
            [this](QDBusPendingCallWatcher *call) {
        if (call->isError())
            emit notificationFailed(tr("Desktop notification failed: %1").arg(call->error().message()));
        call->deleteLater();
    });
}
