#pragma once

#include <QDBusAbstractAdaptor>
#include <QDBusArgument>
#include <QDBusObjectPath>
#include <QList>
#include <QObject>
#include <QString>
#include <functional>

struct TrayPixmap {
    int width = 0;
    int height = 0;
    QByteArray data;
};
Q_DECLARE_METATYPE(TrayPixmap)
using TrayPixmapList = QList<TrayPixmap>;
Q_DECLARE_METATYPE(TrayPixmapList)

struct TrayToolTip {
    QString iconName;
    TrayPixmapList iconPixmap;
    QString title;
    QString description;
};
Q_DECLARE_METATYPE(TrayToolTip)

QDBusArgument &operator<<(QDBusArgument &argument, const TrayPixmap &pixmap);
const QDBusArgument &operator>>(const QDBusArgument &argument, TrayPixmap &pixmap);
QDBusArgument &operator<<(QDBusArgument &argument, const TrayToolTip &toolTip);
const QDBusArgument &operator>>(const QDBusArgument &argument, TrayToolTip &toolTip);

class TrayItem : public QObject {
    Q_OBJECT
public:
    explicit TrayItem(QObject *parent = nullptr);
    bool isRegistered() const { return m_registered; }
    void setActivateHandler(std::function<void()> handler) { m_activateHandler = std::move(handler); }
    void activate();

private:
    std::function<void()> m_activateHandler;
    bool m_registered = false;
};

class TrayItemAdaptor : public QDBusAbstractAdaptor {
    Q_OBJECT
    Q_CLASSINFO("D-Bus Interface", "org.kde.StatusNotifierItem")
    Q_PROPERTY(QString Category READ category CONSTANT)
    Q_PROPERTY(QString Id READ id CONSTANT)
    Q_PROPERTY(QString Title READ title CONSTANT)
    Q_PROPERTY(QString Status READ status CONSTANT)
    Q_PROPERTY(uint WindowId READ windowId CONSTANT)
    Q_PROPERTY(QString IconName READ iconName CONSTANT)
    Q_PROPERTY(QString IconThemePath READ iconThemePath CONSTANT)
    Q_PROPERTY(TrayPixmapList IconPixmap READ iconPixmap CONSTANT)
    Q_PROPERTY(QString OverlayIconName READ overlayIconName CONSTANT)
    Q_PROPERTY(TrayPixmapList OverlayIconPixmap READ emptyIconPixmap CONSTANT)
    Q_PROPERTY(QString AttentionIconName READ attentionIconName CONSTANT)
    Q_PROPERTY(TrayPixmapList AttentionIconPixmap READ emptyIconPixmap CONSTANT)
    Q_PROPERTY(QString AttentionMovieName READ attentionMovieName CONSTANT)
    Q_PROPERTY(TrayToolTip ToolTip READ toolTip CONSTANT)
    Q_PROPERTY(bool ItemIsMenu READ itemIsMenu CONSTANT)
    Q_PROPERTY(QDBusObjectPath Menu READ menu CONSTANT)

public:
    explicit TrayItemAdaptor(TrayItem *item);
    QString category() const { return "ApplicationStatus"; }
    QString id() const { return "pomo"; }
    QString title() const { return "Pomo"; }
    QString status() const { return "Active"; }
    uint windowId() const { return 0; }
    QString iconName() const { return "pomo"; }
    QString iconThemePath() const { return {}; }
    TrayPixmapList iconPixmap() const { return {}; }
    TrayPixmapList emptyIconPixmap() const { return {}; }
    QString overlayIconName() const { return {}; }
    QString attentionIconName() const { return {}; }
    QString attentionMovieName() const { return {}; }
    TrayToolTip toolTip() const;
    bool itemIsMenu() const { return false; }
    QDBusObjectPath menu() const { return QDBusObjectPath("/"); }

public slots:
    void Activate(int, int);
    void SecondaryActivate(int, int);
    void ContextMenu(int, int);
    void Scroll(int, const QString &);

signals:
    void NewTitle();
    void NewIcon();
    void NewAttentionIcon();
    void NewOverlayIcon();
    void NewToolTip();
    void NewStatus(const QString &status);

private:
    TrayItem *m_item;
};
