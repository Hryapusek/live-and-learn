import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtQuick.Window
import QtQuick3D
import QtQuick3D.Helpers

import DamnCube

Window {
    width: 1000
    height: 700
    visible: true
    title: "Terrain Explorer"

    View3D {
        anchors.fill: parent
        camera: debugCamera

        RowLayout {
            anchors.left: parent.left
            anchors.top: parent.top
            
            Label {
                visible: true
                text: `position: ${debugCamera.position}`
                color: "white"
                font.pixelSize: 16
            }
        }

        environment: SceneEnvironment {
            backgroundMode: SceneEnvironment.Color
            clearColor: "#252830"
        }

        Ground {
            position: Qt.vector3d(0, 0, 0)
            AxisHelper {
                enableAxisLines: true
                enableXZGrid: true
                enableXYGrid: false
                enableYZGrid: false
                gridColor: Qt.rgba(0.8, 0.8, 0.8, 1)
                gridOpacity: 0.5
            }
        }

        Node {
            // eulerRotation.x: -30
            position: Qt.vector3d(0, 3 * 100, -4*100)


            PerspectiveCamera {
                id: debugCamera
            }
        }

        WasdController {
            controlledObject: debugCamera
            speed: 1.0       // базовая скорость
            shiftSpeed: 3.0  // ускорение с зажатым Shift
        }

        DirectionalLight {
            eulerRotation.x: -90
            position: Qt.vector3d(0, 100 * 100, 0)
            // eulerRotation.y: -35
            brightness: 1
        }
    }
}