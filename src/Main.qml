import QtQuick
import QtQuick.Controls
import QtQuick.Controls.Material
import QtQuick.Layouts

ApplicationWindow {
    id: win
    width: 900; height: 720; minimumWidth: 660; minimumHeight: 620
    visible: true
    title: qsTr("Pomo — focus, one round at a time")
    color: "#101114"
    Material.theme: Material.Dark
    Material.accent: theme.accent
    Material.roundedScale: theme.radius

    Shortcut { sequence: "Space"; context: Qt.ApplicationShortcut; onActivated: backend.toggle() }
    Shortcut { sequence: "R"; context: Qt.ApplicationShortcut; onActivated: backend.reset() }
    Shortcut { sequence: "Q"; context: Qt.ApplicationShortcut; onActivated: Qt.quit() }

    Rectangle {
        anchors.fill: parent
        color: "#101114"
        gradient: Gradient {
            GradientStop { position: 0; color: "#17191e" }
            GradientStop { position: 1; color: "#101114" }
        }
    }
    ColumnLayout {
        anchors.fill: parent; anchors.margins: 34; spacing: 0
        RowLayout {
            Layout.fillWidth: true
            ColumnLayout {
                spacing: 3
                Label { text: "P O M O"; color: theme.accent; font.pixelSize: 13; font.bold: true; font.letterSpacing: 3 }
                Label { text: qsTr("Make room for deep work."); color: "#92949c"; font.pixelSize: 14 }
            }
            Item { Layout.fillWidth: true }
            Rectangle {
                radius: 18; color: "#202228"; border.color: "#30323a"; implicitWidth: badge.implicitWidth + 24; implicitHeight: 38
                Row { id: badge; anchors.centerIn: parent; spacing: 8
                    Text { text: "✦"; color: theme.accent; font.pixelSize: 15 }
                    Label { text: qsTr("%1 rounds today").arg(backend.completed); color: "#d7d8dd"; font.pixelSize: 13 }
                }
            }
        }

        Item { Layout.fillHeight: true; Layout.minimumHeight: 12 }
        RowLayout {
            Layout.alignment: Qt.AlignHCenter; spacing: 8
            Repeater {
                model: [qsTr("Focus"), qsTr("Short break"), qsTr("Long break")]
                delegate: Rectangle {
                    required property string modelData
                    property bool chosen: backend.session === modelData
                    width: sessionLabel.implicitWidth + 30; height: 38; radius: Math.min(4, theme.radius)
                    color: chosen ? "#292b31" : "transparent"
                    border.color: chosen ? "#3c3e45" : "transparent"
                    Label { id: sessionLabel; anchors.centerIn: parent; text: modelData; color: parent.chosen ? "#f3f3f5" : "#83858e"; font.pixelSize: 13; font.bold: parent.chosen }
                    MouseArea { anchors.fill: parent; onClicked: backend.selectSession(modelData) }
                }
            }
        }
        Item { height: 24 }
        Item {
            Layout.alignment: Qt.AlignHCenter
            Layout.preferredWidth: Math.min(400, win.width - 100); Layout.preferredHeight: Layout.preferredWidth
            Rectangle {
                anchors.fill: parent; radius: width / 2; color: "#17191e"
                border.color: "#292b31"; border.width: 1
            }
            Canvas {
                id: ring; anchors.fill: parent
                property real progress: backend.duration > 0 ? backend.remaining / backend.duration : 1
                onProgressChanged: requestPaint()
                onPaint: {
                    var ctx = getContext("2d"); ctx.reset()
                    var c = width / 2, r = c - 9
                    ctx.beginPath(); ctx.arc(c, c, r, 0, Math.PI * 2)
                    ctx.strokeStyle = "#292b31"; ctx.lineWidth = 3; ctx.stroke()
                    ctx.beginPath(); ctx.arc(c, c, r, -Math.PI / 2, -Math.PI / 2 + Math.PI * 2 * progress)
                    ctx.strokeStyle = theme.accent; ctx.lineWidth = 4; ctx.lineCap = "round"; ctx.stroke()
                }
            }
            Column {
                anchors.centerIn: parent; spacing: 4
                Label { anchors.horizontalCenter: parent.horizontalCenter; text: backend.session.toUpperCase(); color: "#8c8f98"; font.pixelSize: 11; font.bold: true; font.letterSpacing: 2 }
                Label { anchors.horizontalCenter: parent.horizontalCenter; text: backend.clock; color: "#f4f4f6"; font.pixelSize: Math.min(76, win.width * 0.105); font.weight: Font.Light; font.family: "monospace" }
                Label { anchors.horizontalCenter: parent.horizontalCenter; text: backend.running ? qsTr("YOU'RE IN THE ZONE") : qsTr("READY WHEN YOU ARE"); color: theme.accent; font.pixelSize: 10; font.bold: true; font.letterSpacing: 1.7; topPadding: 8 }
            }
        }
        Item { height: 24 }
        Button {
            Layout.alignment: Qt.AlignHCenter; Layout.preferredWidth: 210; Layout.preferredHeight: 56
            text: backend.running ? qsTr("PAUSE") : (backend.remaining === backend.duration ? qsTr("START FOCUS") : qsTr("RESUME"))
            font.pixelSize: 13; font.bold: true; font.letterSpacing: 1.4
            onClicked: backend.toggle()
            Material.background: theme.accent
            Material.foreground: "#141414"
            Material.roundedScale: theme.radius
        }
        Item { height: 16 }
        RowLayout {
            Layout.alignment: Qt.AlignHCenter; spacing: 6
            Label { text: qsTr("Space"); color: "#a3a5ac"; font.pixelSize: 11; font.bold: true }
            Label { text: qsTr("to start / pause"); color: "#656871"; font.pixelSize: 11 }
            Label { text: "·"; color: "#484a51"; font.pixelSize: 12; leftPadding: 8; rightPadding: 8 }
            Label { text: qsTr("R"); color: "#a3a5ac"; font.pixelSize: 11; font.bold: true }
            Label { text: qsTr("to reset"); color: "#656871"; font.pixelSize: 11 }
        }
        Item { Layout.fillHeight: true; Layout.minimumHeight: 8 }
        Rectangle {
            Layout.fillWidth: true; height: 1; color: "#27292f"
        }
        RowLayout {
            Layout.fillWidth: true; Layout.topMargin: 17
            Label { text: qsTr("One thing at a time."); color: "#858791"; font.pixelSize: 13 }
            Item { Layout.fillWidth: true }
            Row { spacing: 7
                Repeater {
                    model: 4
                    delegate: Rectangle {
                        required property int index
                        width: 8; height: 8; radius: 4
                        color: index < backend.completed % 5 ? theme.accent : "#34363d"
                    }
                }
            }
            Label { text: qsTr("CYCLE"); color: "#595b63"; font.pixelSize: 10; font.bold: true; font.letterSpacing: 1; leftPadding: 6 }
        }
    }
    Connections {
        target: backend
        function onFinished() { finishToast.open() }
    }
    Popup {
        id: finishToast; anchors.centerIn: Overlay.overlay; padding: 20
        background: Rectangle { color: "#25272d"; radius: Math.min(8, theme.radius); border.color: "#3c3f47" }
        contentItem: Label { text: qsTr("Round complete. Take a breath."); color: "#f2f2f4"; font.pixelSize: 15 }
        onOpened: closeTimer.start()
        Timer { id: closeTimer; interval: 2800; onTriggered: finishToast.close() }
    }
}
