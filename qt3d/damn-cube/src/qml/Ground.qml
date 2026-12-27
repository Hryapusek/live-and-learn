import QtQuick
import QtQuick3D

import DamnCube

Node {
    id: root

    property double xMeters: 10
    property double zMeters: 10

    property double xLinesPerMeter: 1
    property double zLinesPerMeter: 1

    readonly property double xLineCount: xMeters / xLinesPerMeter
    readonly property double heightLineCount: zMeters / zLinesPerMeter

    readonly property double xOriginUnits: -xMeters * RenderConstants.unitsPerMeter / 2
    readonly property double zOriginUnits: -zMeters * RenderConstants.unitsPerMeter / 2

    readonly property double lineWidthCm: 3

    Repeater3D {
        model: xLineCount

        
        Component.onCompleted: {
            console.log(`[GROUND] xLineCount: ${xLineCount}`)
            console.log(`[GROUND] RenderConstants: ${RenderConstants}`)
            console.log(`[GROUND] RenderConstants.unitsPerMeter: ${RenderConstants.unitsPerMeter}`)
        }
        

        delegate: Node {
            required property int index

            Model {
                readonly property double cubeSingleCm: RenderConstants.unitsPerMeter / 100 / 100
                source: "#Cube" 
                scale: Qt.vector3d(cubeSingleCm * lineWidthCm, cubeSingleCm * lineWidthCm, cubeSingleCm * zMeters * 100)
                position: Qt.vector3d(root.xOriginUnits + index * root.xLinesPerMeter * RenderConstants.unitsPerMeter, 0, root.zOriginUnits)
                materials: PrincipledMaterial {
                    baseColor: '#ffffff'
                    roughness: 0.2
                    cullMode: Material.NoCulling
                }

                Component.onCompleted: {
                    console.log(`[GROUND] ${index}: ${position}`)
                }
            }
        }
    }
}
