#include "theme.h"
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QRegularExpression>
#include <QProcess>

Theme::Theme(QObject *parent) : QObject(parent) {
    m_debounce.setSingleShot(true);
    m_debounce.setInterval(100);
    connect(&m_watcher, &QFileSystemWatcher::directoryChanged, this, [this] { m_debounce.start(); });
    connect(&m_watcher, &QFileSystemWatcher::fileChanged, this, [this] { m_debounce.start(); });
    connect(&m_debounce, &QTimer::timeout, this, &Theme::reload);
    reload();
}

void Theme::reload() {
    const auto old = m_accent;
    const QString dir = QDir::homePath() + "/.local/state/omarchy/current";
    const QString path = dir + "/theme/colors.toml";
    const auto watched = m_watcher.files() + m_watcher.directories();
    if (!watched.isEmpty()) m_watcher.removePaths(watched);
    for (const auto &p : {dir, dir + "/theme", path})
        if (QFileInfo::exists(p)) m_watcher.addPath(p);
    QFile file(path);
    if (file.open(QIODevice::ReadOnly)) {
        const auto match = QRegularExpression(R"(accent\s*=\s*["'](#[0-9a-fA-F]{6})["'])")
            .match(QString::fromUtf8(file.readAll()));
        if (match.hasMatch()) m_accent = match.captured(1);
    }
    if (old != m_accent) emit changed();
    // Hyprland reports the effective rounding, including theme overrides.
    QProcess p;
    p.start("hyprctl", {"-j", "getoption", "decoration:rounding"});
    if (p.waitForFinished(250)) {
        const auto match = QRegularExpression("\\\"int\\\"\\s*:\\s*(\\d+)")
            .match(QString::fromUtf8(p.readAllStandardOutput()));
        if (match.hasMatch() && match.captured(1).toInt() != m_radius) {
            m_radius = match.captured(1).toInt();
            emit changed();
        }
    }
}
