import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtQuick.Window
import QtQuick3D
import QtQuick3D.Helpers

import DamnCube

Window {
    id: window
    width: 1000
    height: 700
    visible: true
    title: "Terrain Explorer"

    property bool cameraSwitcher: false

    View3D {
        anchors.fill: parent
        camera: window.cameraSwitcher ? debugCamera : damnCube.cubeCamera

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

        FrameAnimation {
            running: true

            onTriggered: {
                // console.log("Delta time:", frameTime)
                Game.step(frameTime)
            }
        }

        DamnCube {
            id: damnCube
            cubeState: Game.cubeState
        }

        CubeKeyboardInput {
            handler: Game.cubeInputHandler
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
            position: Qt.vector3d(0, 3 * 100, -4*100)


            PerspectiveCamera {
                id: debugCamera
            }
        }

        // WasdController {
        //     controlledObject: debugCamera
        //     speed: 1.0       // базовая скорость
        //     shiftSpeed: 3.0  // ускорение с зажатым Shift
        // }

        DirectionalLight {
            eulerRotation.x: -45
            position: Qt.vector3d(-100*10, 10 * 100, 0)
            // eulerRotation.y: -35
            brightness: 1
        }
    }

    Shortcut {
        sequence: "F1"
        autoRepeat: false

        onActivated: {
            window.cameraSwitcher = !window.cameraSwitcher
        }
    }
}