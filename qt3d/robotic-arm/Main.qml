import QtQuick
import QtQuick.Window
import QtQuick3D

import RoboticArm

Window {
    width: 1000
    height: 700
    visible: true
    title: "Terrain Explorer"

    View3D {
        anchors.fill: parent

        environment: SceneEnvironment {
            backgroundMode: SceneEnvironment.Color
            clearColor: "#252830"
        }

        Node {
            eulerRotation.x: -20
            position: Qt.vector3d(0, 30, 70)

            PerspectiveCamera {
                id: camera
                
                // SequentialAnimation on position.z {
                //     loops: Animation.Infinite
                //     NumberAnimation {
                //         from: 250
                //         to: -200
                //         duration: 500
                //         easing.type: Easing.InOutSine
                //     }
                //     NumberAnimation {
                //         from: -200
                //         to: 250
                //         duration: 500
                //         easing.type: Easing.InOutSine
                //     }
                // }
            }
        }

        DirectionalLight {
            eulerRotation.x: -35
            // eulerRotation.y: -35
            brightness: 1
        }

        RoboticArm {
            NumberAnimation on baseRotationAngle {
                from: 0; to: 360; duration: 4000; loops: Animation.Infinite
            }
            
            NumberAnimation on rotationAngleQ1 {
                from: 0
                to: 360
                duration: 2000
                loops: Animation.Infinite
            }
        }
    }
}