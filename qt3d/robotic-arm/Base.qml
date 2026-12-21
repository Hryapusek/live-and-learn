import QtQuick
import QtQuick3D
import QtQuick3D.AssetUtils

import RoboticArm

Node {
    default property alias content: firstPivot.data
    property alias rotationAngleQ1: firstPivot.rotationAngleQ1
    readonly property var vector3d: firstPivot.position

    readonly property double baseDiameterCm: 20
    readonly property double baseRadiusCm: 10
    readonly property double baseHeightCm: 3

    id: cyllindricBase
    position: Qt.vector3d(0, 0, 0)

    Model {
        id: basePlatformSphere
        source: "#Sphere"
        scale: Qt.vector3d(baseDiameterCm / 100, baseHeightCm / 100, baseDiameterCm / 100)
        position: Qt.vector3d(0, 0, 0)
        materials: PrincipledMaterial {
            baseColor: '#646464'
            roughness: 0.2
        }
    }

    Model {
        id: crossX
        source: "#Cube" 
        scale: Qt.vector3d(baseDiameterCm / 100, baseHeightCm / 100, verticalRoot.verticalPlankWidthCm / 100)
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
        scale: Qt.vector3d(verticalRoot.verticalPlankWidthCm / 100, baseHeightCm / 100, baseDiameterCm / 100)
        position: Qt.vector3d(0, 0, 0)
        materials: PrincipledMaterial {
            baseColor: '#000000'
            roughness: 0.2
            cullMode: Material.NoCulling
        }
    }

    Node {
        id: verticalRoot
        property double heightCm: baseDiameterCm / 5
        property double verticalPlankX: baseRadiusCm / 2
        property double verticalPlankWidthCm: baseDiameterCm / 10

        Model {
            source: "#Cube" 
            scale: Qt.vector3d(verticalRoot.verticalPlankWidthCm / 100, verticalRoot.heightCm / 100, verticalRoot.verticalPlankWidthCm / 100)
            position: Qt.vector3d(verticalRoot.verticalPlankX, verticalRoot.heightCm / 2 + baseHeightCm / 2, 0)
            materials: PrincipledMaterial {
                baseColor: '#646464'
                roughness: 0.2
                cullMode: Material.NoCulling
            }
        }

        Model {
            source: "#Cube" 
            scale: Qt.vector3d(verticalRoot.verticalPlankWidthCm / 100, verticalRoot.heightCm / 100, verticalRoot.verticalPlankWidthCm / 100)
            position: Qt.vector3d(-verticalRoot.verticalPlankX, verticalRoot.heightCm / 2 + baseHeightCm / 2, 0)
            materials: PrincipledMaterial {
                baseColor: '#646464'
                roughness: 0.2
                cullMode: Material.NoCulling
            }
        }

        Node {
            id: firstPivot

            property double positionY: baseDiameterCm / 5
            property double rotationAngleQ1: 45
            rotation: Quaternion.fromAxisAndAngle(Qt.vector3d(1, 0, 0), rotationAngleQ1)
            position: Qt.vector3d(0, positionY, 0)

            Model {
                id: basePlatformCylinder
                source: "#Cylinder"
                scale: Qt.vector3d(0.01, (verticalRoot.verticalPlankX * 2 + verticalRoot.verticalPlankWidthCm + 0.01) / 100, 0.01)
                rotation: Quaternion.fromAxisAndAngle(Qt.vector3d(0, 0, 1), -90)
                materials: PrincipledMaterial {
                    baseColor: '#474747'
                    roughness: 0.2
                }
            }

            Node {
                position: Qt.vector3d(verticalRoot.verticalPlankX + verticalRoot.verticalPlankWidthCm / 2, 0, 0)
                rotation: Quaternion.fromAxisAndAngle(Qt.vector3d(0, 1, 0), 90)

                Model {
                    source: "#Cube" 
                    scale: Qt.vector3d(0.01, 0.001, 0.001)
                    position: Qt.vector3d(0, 0, 0)
                    materials: PrincipledMaterial {
                        baseColor: '#000000'
                        roughness: 0.2
                        cullMode: Material.NoCulling
                    }
                }

                Model {
                    source: "#Cube" 
                    scale: Qt.vector3d(0.001, 0.01, 0.001)
                    position: Qt.vector3d(0, 0, 0)
                    materials: PrincipledMaterial {
                        baseColor: '#000000'
                        roughness: 0.2
                        cullMode: Material.NoCulling
                    }
                }
            }

            Node {
                position: Qt.vector3d(-(verticalRoot.verticalPlankX + verticalRoot.verticalPlankWidthCm / 2), 0, 0)
                rotation: Quaternion.fromAxisAndAngle(Qt.vector3d(0, 1, 0), 90)

                Model {
                    source: "#Cube" 
                    scale: Qt.vector3d(0.01, 0.001, 0.001)
                    position: Qt.vector3d(0, 0, 0)
                    materials: PrincipledMaterial {
                        baseColor: '#000000'
                        roughness: 0.2
                        cullMode: Material.NoCulling
                    }
                }

                Model {
                    source: "#Cube" 
                    scale: Qt.vector3d(0.001, 0.01, 0.001)
                    position: Qt.vector3d(0, 0, 0)
                    materials: PrincipledMaterial {
                        baseColor: '#000000'
                        roughness: 0.2
                        cullMode: Material.NoCulling
                    }
                }
            }
        }
    }

    RuntimeLoader {
        source: "/home/hryapusek/media/hard/mywork/live-and-learn/qt3d/robotic-arm/assets/Harbor B&B Italia_Armchair N281026.obj"
        position: Qt.vector3d(30, 0, 0)
        scale: Qt.vector3d(0.03, 0.03, 0.03)
        rotation: Quaternion.fromAxisAndAngle(Qt.vector3d(1, 0, 0), -90)
    }
}
