QT += core gui qml quick quickcontrols2 dbus
CONFIG += c++17 release
TARGET = pomo
TEMPLATE = app
HEADERS += src/backend.h src/theme.h src/trayitem.h
SOURCES += src/main.cpp src/backend.cpp src/theme.cpp src/trayitem.cpp
RESOURCES += src/resources.qrc
