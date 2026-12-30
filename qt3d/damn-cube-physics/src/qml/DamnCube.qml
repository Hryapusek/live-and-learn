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
            lighting: PrincipledMaterial.NoLighting

            baseColorMap: Texture {

                sourceItem: Canvas {
                    width: 128
                    height: 128
                    onPaint: {
                        var ctx = getContext("2d");
                        ctx.fillStyle = "white";
                        ctx.fillRect(0, 0, width, height);
                        ctx.strokeStyle = "#222222"; // Edge color
                        ctx.lineWidth = 8; // Edge thickness
                        ctx.strokeRect(0, 0, width, height);
                    }
                }

            }

        }

    }

    PerspectiveCamera {
        id: cubeCamera

        eulerRotation.x: -30
        position: Qt.vector3d(0, 200, 300)
    }

}
