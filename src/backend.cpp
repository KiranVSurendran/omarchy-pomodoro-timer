#include "backend.h"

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
        if (m_session == "Focus") ++m_completed;
        emit finished();
    }
    emit changed();
}
