import DamnCube
import QtQuick
import QtQuick3D

Node {
    required property CubeState cubeState
    property alias cubeCamera: cubeCamera

    position: RenderConstants.toRenderUnits(cubeState.position)
    rotation: cubeState.rotation
  
    Model {
        source: "#Cube"

        materials: PrincipledMaterial {
            baseColor: "orange"
            roughness: 0.2
            cullMode: Material.NoCulling
            lighting: PrincipledMaterial.NoLighting
        }
    }

    PerspectiveCamera {
      id: cubeCamera
      eulerRotation.x: -30
      position: Qt.vector3d(0, 200, 300)
    }
}
