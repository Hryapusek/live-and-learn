import QtQuick
import QtQuick3D

import DamnCube

Node {
    id: root

    property double xMeters: 20
    property double zMeters: 10

    property double xLinesPerMeter: 1
    property double zLinesPerMeter: 1

    readonly property double xLineCount: xMeters / xLinesPerMeter + 1
    readonly property double zLineCount: zMeters / zLinesPerMeter + 1

    readonly property double xOriginUnits: root.position.x + -xMeters * RenderConstants.unitsPerMeter / 2
    readonly property double zOriginUnits: root.position.z + -zMeters * RenderConstants.unitsPerMeter / 2

    readonly property double lineWidthCm: 3
        
    Repeater3D {
        model: xLineCount
        
        Component.onCompleted: {
            // console.log(`[GROUND] xLineCount: ${xLineCount}`)
            // console.log(`[GROUND] RenderConstants: ${RenderConstants}`)
            // console.log(`[GROUND] RenderConstants.unitsPerMeter: ${RenderConstants.unitsPerMeter}`)
            // console.log(`[GROUND] root.xOriginUnits: ${root.xOriginUnits}`)
            // console.log(`[GROUND] root.zOriginUnits: ${root.zOriginUnits}`)
        }

        delegate: Node {
            required property int index

            Model {
                readonly property double cubeSingleCm: RenderConstants.unitsPerMeter / 100 / 100
                source: "#Cube" 
                scale: Qt.vector3d(cubeSingleCm * lineWidthCm, cubeSingleCm * lineWidthCm, cubeSingleCm * zMeters * 100)
                position: Qt.vector3d(root.xOriginUnits + index * root.xLinesPerMeter * RenderConstants.unitsPerMeter, root.position.y, root.position.z)
                materials: PrincipledMaterial {
                    baseColor: '#ffffff'
                    roughness: 0.2
                    cullMode: Material.NoCulling
                }

                Component.onCompleted: {
                    // console.log(`[GROUND] ${index}: ${position}`)
                }
            }
        }
    }

    Repeater3D {
        model: zLineCount
        
        Component.onCompleted: {
            // console.log(`[GROUND] xLineCount: ${xLineCount}`)
            // console.log(`[GROUND] RenderConstants: ${RenderConstants}`)
            // console.log(`[GROUND] RenderConstants.unitsPerMeter: ${RenderConstants.unitsPerMeter}`)
            // console.log(`[GROUND] root.xOriginUnits: ${root.xOriginUnits}`)
            // console.log(`[GROUND] root.zOriginUnits: ${root.zOriginUnits}`)
        }

        delegate: Node {
            required property int index

            Model {
                readonly property double cubeSingleCm: RenderConstants.unitsPerMeter / 100 / 100
                source: "#Cube" 
                scale: Qt.vector3d(cubeSingleCm * xMeters * 100, cubeSingleCm * lineWidthCm, cubeSingleCm * lineWidthCm)
                position: Qt.vector3d(root.position.x, root.position.y, root.zOriginUnits + index * root.zLinesPerMeter * RenderConstants.unitsPerMeter)
                materials: PrincipledMaterial {
                    baseColor: '#ff0000'
                    roughness: 0.2
                    cullMode: Material.NoCulling
                }

                Component.onCompleted: {
                    // console.log(`[GROUND] ${index}: ${position}`)
                }
            }
        }
    }
}
