import QtQuick
import QtQuick.Window

Window {
    width: 360
    height: 640
    visible: true
    title: qsTr("Hxync")
    color: "#1a1a1a"

    Text {
        anchors.centerIn: parent
        text: "Hxync Terminal"
        color: "#00ff00"
        font.pixelSize: 24
    }
}