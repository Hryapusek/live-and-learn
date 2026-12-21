import QtQuick
import QtQuick3D
import QtQuick3D.AssetUtils

import RoboticArm

Node {
    property int rotationAngle: 0

    id: cyllindricBase
    position: Qt.vector3d(0, 0, 0)
    rotation: Quaternion.fromAxisAndAngle(Qt.vector3d(0, 1, 0), rotationAngle)

    Model {
        id: basePlatformSphere
        source: "#Sphere"
        scale: Qt.vector3d(1, 0.01, 1)
        position: Qt.vector3d(0, 0, 0)
        materials: PrincipledMaterial {
            baseColor: '#646464'
            roughness: 0.2
        }
    }

    Model {
        id: crossX
        source: "#Cube" 
        scale: Qt.vector3d(1, 0.03, 0.03)
        position: Qt.vector3d(0, 0, 0)
        materials: PrincipledMaterial {
            baseColor: '#000000'
            roughness: 0.2
            cullMode: Material.NoCulling
        }
    }

    Model {
        id: crossY
        source: "#Cube" 
        scale: Qt.vector3d(0.03, 0.03, 1)
        position: Qt.vector3d(0, 0, 0)
        materials: PrincipledMaterial {
            baseColor: '#000000'
            roughness: 0.2
            cullMode: Material.NoCulling
        }
    }

    RuntimeLoader {
        source: "/home/hryapusek/media/hard/mywork/live-and-learn/qt3d/robotic-arm/assets/Harbor B&B Italia_Armchair N281026.obj"
        position: Qt.vector3d(0, 3, 0)
        scale: Qt.vector3d(0.03, 0.03, 0.03)
        rotation: Quaternion.fromAxisAndAngle(Qt.vector3d(1, 0, 0), -90)
    }
}
