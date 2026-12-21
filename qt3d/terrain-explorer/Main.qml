import QtQuick
import QtQuick.Window
import QtQuick3D

import TerrainExplorer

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

        PerspectiveCamera {
            id: camera
            position: Qt.vector3d(0, 0, 350)
        }

        DirectionalLight {
            eulerRotation.x: -35
            eulerRotation.y: -35
            brightness: 1.5
        }

        Model {
            id: mainObject

            geometry: PlaneGeometry {}

            // eulerRotation.x: 25
            // eulerRotation.y: 35

            scale: Qt.vector3d(6, 6, 1)

            materials: PrincipledMaterial {
                baseColor: "#42a5f5"
                roughness: 0.5
            }
        }

        Model {
            source: "#Rectangle"

            y: -50
            eulerRotation.x: -90

            scale: Qt.vector3d(6, 6, 1)

            materials: PrincipledMaterial {
                baseColor: "#647d52"
                roughness: 1.0
            }
        }
    }
}