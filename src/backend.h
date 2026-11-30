#pragma once

#include <QObject>
#include <QDate>
#include <QElapsedTimer>
#include <QTimer>

class Backend : public QObject {
    Q_OBJECT
    Q_PROPERTY(int remaining READ remaining NOTIFY changed)
    Q_PROPERTY(int duration READ duration NOTIFY changed)
    Q_PROPERTY(int completed READ completed NOTIFY changed)
    Q_PROPERTY(bool running READ running NOTIFY changed)
    Q_PROPERTY(QString session READ session NOTIFY changed)
    Q_PROPERTY(QString clock READ clock NOTIFY changed)

public:
    explicit Backend(QObject *parent = nullptr);
    int remaining() const { return m_remaining; }
    int duration() const { return m_duration; }
    int completed() const { return m_completed; }
    bool running() const { return m_running; }
    QString session() const { return m_session; }
    QString clock() const;

    Q_INVOKABLE void toggle();
    Q_INVOKABLE void reset();
    Q_INVOKABLE void selectSession(const QString &name);

signals:
    void changed();
    void finished(const QString &completedSession);
    void notificationFailed(const QString &message);

private slots:
    void tick();

private:
    void setSession(const QString &name, int minutes);
    void notifyFocusBreak();
    void notifyBreakComplete();
    void finishSession();
    void refreshDailyCount();
    QTimer m_timer;
    QElapsedTimer m_elapsed;
    QDate m_countDate;
    int m_duration = 25 * 60;
    int m_remaining = 25 * 60;
    int m_startedRemaining = 25 * 60;
    int m_completed = 0;
    bool m_running = false;
    QString m_session = "Focus";
};
