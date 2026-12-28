import QtQuick
import DamnCube

Item {
    id: root

    required property CubeInputHandler handler

    focus: true

    function handleKey(event, pressed) {
        switch (event.key) {
        case Qt.Key_W:
            handler.setForward(pressed)
            break
        case Qt.Key_S:
            handler.setBackward(pressed)
            break
        case Qt.Key_A:
            handler.setLeft(pressed)
            break
        case Qt.Key_D:
            handler.setRight(pressed)
            break
        case Qt.Key_Shift:
            handler.setSpeedUp(pressed)
            break
        default:
            return
        }

        event.accepted = true
    }

    Keys.onPressed: function(event) {
        if (!event.isAutoRepeat)
            root.handleKey(event, true)
    }

    Keys.onReleased: function(event) {
        if (!event.isAutoRepeat)
            root.handleKey(event, false)
    }

    onActiveFocusChanged: {
        if (!activeFocus)
            handler.clear()
    }

    Component.onCompleted: forceActiveFocus()
}
