import QtQuick
import QtQuick.Controls
import QtQuick.Controls.Material
import QtQuick.Layouts

ApplicationWindow {
    id: win
    width: 354
    height: 438
    minimumWidth: 354
    maximumWidth: 354
    minimumHeight: 438
    maximumHeight: 438
    visible: true
    title: qsTr("Pomo — focus overlay")
    color: "transparent"
    flags: Qt.FramelessWindowHint | Qt.WindowStaysOnTopHint
    Material.theme: Material.Dark
    Material.accent: theme.accent
    Material.roundedScale: theme.radius

    Shortcut { sequence: "Space"; context: Qt.ApplicationShortcut; onActivated: backend.toggle() }
    Shortcut { sequence: "R"; context: Qt.ApplicationShortcut; onActivated: backend.reset() }
    Shortcut { sequence: "Escape"; context: Qt.ApplicationShortcut; onActivated: win.hide() }
    Shortcut { sequence: "Q"; context: Qt.ApplicationShortcut; onActivated: Qt.quit() }

    Rectangle {
        anchors.fill: parent
        radius: 24
        color: Qt.rgba(0.035, 0.04, 0.05, 0.9)
        border.color: Qt.rgba(1, 1, 1, 0.12)
        border.width: 1

        ColumnLayout {
            anchors.fill: parent
            anchors.margins: 22
            spacing: 0

            RowLayout {
                Layout.fillWidth: true
                spacing: 10
                Rectangle {
                    width: 32; height: 32; radius: 10
                    color: theme.accent
                    Text { anchors.centerIn: parent; text: "◷"; color: "#17191e"; font.pixelSize: 21; font.bold: true }
                }
                ColumnLayout {
                    spacing: 1
                    Label { text: "POMO"; color: "#f2f2f4"; font.pixelSize: 12; font.bold: true; font.letterSpacing: 2 }
                    Label { text: qsTr("FOCUS OVERLAY"); color: "#777a83"; font.pixelSize: 9; font.bold: true; font.letterSpacing: 1.3 }
                }
                Item { Layout.fillWidth: true }
                Label { text: "×"; color: "#858791"; font.pixelSize: 20; Layout.preferredWidth: 24; horizontalAlignment: Text.AlignHCenter
                    MouseArea { anchors.fill: parent; onClicked: win.hide(); cursorShape: Qt.PointingHandCursor }
                }
            }
            // Dragging the top strip lets the overlay sit wherever it is useful.
            MouseArea {
                Layout.fillWidth: true
                Layout.preferredHeight: 12
                cursorShape: Qt.SizeAllCursor
                property point pressOffset
                onPressed: pressOffset = Qt.point(mouse.x, mouse.y)
                onPositionChanged: if (pressed) { win.x += mouse.x - pressOffset.x; win.y += mouse.y - pressOffset.y }
            }

            RowLayout {
                Layout.alignment: Qt.AlignHCenter
                spacing: 5
                Repeater {
                    model: [qsTr("Focus"), qsTr("Short break"), qsTr("Long break")]
                    delegate: Rectangle {
                        required property string modelData
                        property bool chosen: backend.session === modelData
                        width: tabLabel.implicitWidth + 18; height: 30
                        radius: Math.min(4, theme.radius)
                        color: chosen ? "#2b2d34" : "transparent"
                        Label { id: tabLabel; anchors.centerIn: parent; text: modelData; color: parent.chosen ? "#f1f1f3" : "#858791"; font.pixelSize: 10; font.bold: parent.chosen }
                        MouseArea { anchors.fill: parent; onClicked: backend.selectSession(modelData); cursorShape: Qt.PointingHandCursor }
                    }
                }
            }

            Item { Layout.fillHeight: true; Layout.minimumHeight: 10 }
            Item {
                Layout.alignment: Qt.AlignHCenter
                Layout.preferredWidth: 205
                Layout.preferredHeight: 205
                Rectangle { anchors.fill: parent; radius: width / 2; color: "#1d1f25"; border.color: "#2d3037"; border.width: 1 }
                Canvas {
                    id: ring
                    anchors.fill: parent
                    property real progress: backend.duration > 0 ? backend.remaining / backend.duration : 1
                    onProgressChanged: requestPaint()
                    onPaint: {
                        var ctx = getContext("2d"); ctx.reset()
                        var c = width / 2, r = c - 7
                        ctx.beginPath(); ctx.arc(c, c, r, 0, Math.PI * 2)
                        ctx.strokeStyle = "#30323a"; ctx.lineWidth = 3; ctx.stroke()
                        ctx.beginPath(); ctx.arc(c, c, r, -Math.PI / 2, -Math.PI / 2 + Math.PI * 2 * progress)
                        ctx.strokeStyle = theme.accent; ctx.lineWidth = 4; ctx.lineCap = "round"; ctx.stroke()
                    }
                }
                Column {
                    anchors.centerIn: parent
                    spacing: 2
                    Label { anchors.horizontalCenter: parent.horizontalCenter; text: backend.session.toUpperCase(); color: "#92949c"; font.pixelSize: 9; font.bold: true; font.letterSpacing: 2 }
                    Label { anchors.horizontalCenter: parent.horizontalCenter; text: backend.clock; color: "#f4f4f6"; font.pixelSize: 43; font.weight: Font.Light; font.family: "monospace" }
                    Label { anchors.horizontalCenter: parent.horizontalCenter; text: backend.running ? qsTr("IN THE ZONE") : qsTr("READY WHEN YOU ARE"); color: theme.accent; font.pixelSize: 8; font.bold: true; font.letterSpacing: 1.3; topPadding: 5 }
                }
            }
            Item { Layout.fillHeight: true; Layout.minimumHeight: 10 }

            Button {
                Layout.fillWidth: true
                Layout.preferredHeight: 46
                text: backend.running ? qsTr("PAUSE") : (backend.remaining === backend.duration ? qsTr("START %1").arg(backend.session.toUpperCase()) : qsTr("RESUME"))
                font.pixelSize: 11; font.bold: true; font.letterSpacing: 1.3
                onClicked: backend.toggle()
                Material.background: theme.accent
                Material.foreground: "#141414"
                Material.roundedScale: theme.radius
            }
            RowLayout {
                Layout.fillWidth: true
                Layout.topMargin: 12
                Label { text: qsTr("%1 rounds today").arg(backend.completed); color: "#92949c"; font.pixelSize: 10 }
                Item { Layout.fillWidth: true }
                Label { text: qsTr("Space: start/pause   ·   R: reset"); color: "#666972"; font.pixelSize: 9 }
            }
        }
    }
    Connections {
        target: backend
        function onFinished(completedSession) {
            finishToastText.text = completedSession === "Focus"
                ? qsTr("Focus round complete. Time for water and a screen break.")
                : qsTr("Break complete. Your next focus session is ready.")
            finishToast.open()
        }
    }
    Popup {
        id: finishToast
        anchors.centerIn: Overlay.overlay
        padding: 16
        background: Rectangle { color: "#25272d"; radius: Math.min(8, theme.radius); border.color: "#3c3f47" }
        contentItem: Label { id: finishToastText; color: "#f2f2f4"; font.pixelSize: 14 }
        onOpened: closeTimer.start()
        Timer { id: closeTimer; interval: 2800; onTriggered: finishToast.close() }
    }
    Popup {
        id: notificationErrorToast
        anchors.centerIn: Overlay.overlay
        padding: 16
        background: Rectangle { color: "#25272d"; radius: Math.min(8, theme.radius); border.color: "#3c3f47" }
        contentItem: Label { id: notificationErrorText; color: "#f2f2f4"; font.pixelSize: 13; wrapMode: Text.Wrap; width: 270 }
        onOpened: errorCloseTimer.start()
        Timer { id: errorCloseTimer; interval: 5000; onTriggered: notificationErrorToast.close() }
    }
    Connections {
        target: backend
        function onNotificationFailed(message) {
            notificationErrorText.text = message
            notificationErrorToast.open()
        }
    }
}
