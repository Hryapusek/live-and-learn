// qml_registrations.h (located directly in CMAKE_CURRENT_SOURCE_DIR)
#pragma once
#include <QtQml/qqml.h>
#include <damn-cube/render_constants.h>

struct RenderConstantsForeign
{
    Q_GADGET
    QML_FOREIGN(RenderConstants)
    QML_NAMED_ELEMENT(RenderConstants) // or QML_ELEMENT
    QML_SINGLETON
    QML_UNCREATABLE("This is just a class with constants")
};
