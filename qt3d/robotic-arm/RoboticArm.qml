import QtQuick
import QtQuick3D
import QtQuick3D.AssetUtils

import RoboticArm

Node {
    property alias baseRotationAngle: cyllindricBase.baseRotationAngle

    readonly property int baseDiameterCm: 20
    readonly property int baseRadiusCm: 10
    readonly property int baseHeightCm: 3

    position: Qt.vector3d(0, 0, 0)

    Base {
      id: cyllindricBase
    }
}
