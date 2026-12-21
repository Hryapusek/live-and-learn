#include "PlaneGeometry.hpp"

#include <qvector3d.h>
#include <cstddef>
#include <cstdint>

namespace {

struct Vertex {
    float x, y, z;
    float nx, ny, nz;
    float u, v;
};

}

PlaneGeometry::PlaneGeometry()
{
    buildGeometry();
}

void PlaneGeometry::buildGeometry()
{
    const Vertex vertices[] = {
        // Position        Normal       UV
        {-50, -50, 0,      0, 0, 1,     0, 0},
        { 50, -50, 0,      0, 0, 1,     1, 0},
        { 50,  50, 0,      0, 0, 1,     1, 1},
        {-50,  50, 0,      0, 0, 1,     0, 1}
    };

    const uint32_t indices[] = {
        0, 1, 2,
        0, 2, 3
    };

    clear();

    setVertexData(QByteArray(
        reinterpret_cast<const char *>(vertices),
        sizeof(vertices)
    ));

    setIndexData(QByteArray(
        reinterpret_cast<const char *>(indices),
        sizeof(indices)
    ));

    setStride(sizeof(Vertex));

    setPrimitiveType(PrimitiveType::Triangles);

    addAttribute(
        Attribute::PositionSemantic,
        offsetof(Vertex, x),
        Attribute::F32Type
    );

    addAttribute(
        Attribute::NormalSemantic,
        offsetof(Vertex, nx),
        Attribute::F32Type
    );

    addAttribute(
        Attribute::TexCoord0Semantic,
        offsetof(Vertex, u),
        Attribute::F32Type
    );

    addAttribute(
        Attribute::IndexSemantic,
        0,
        Attribute::U32Type
    );

    setBounds(
        QVector3D(-50, -50, 0),
        QVector3D( 50,  50, 0)
    );

    update();
}