import QtQuick
import QtQuick3D
import QtQuick3D.AssetUtils

import RoboticArm

Node {
    property double baseRotationAngle: 0
    property alias rotationAngleQ1: cyllindricBase.rotationAngleQ1

    readonly property int baseDiameterCm: 20
    readonly property int baseRadiusCm: 10
    readonly property int baseHeightCm: 3

    position: Qt.vector3d(0, 0, 0)
    rotation: Quaternion.fromAxisAndAngle(Qt.vector3d(0, 1, 0), baseRotationAngle)

    Base {
      id: cyllindricBase
    }
}
