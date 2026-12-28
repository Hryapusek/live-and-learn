#pragma once
#include <QtQml/qqml.h>
#include <damn-cube/render_constants.h>
#include <damn-cube/core/game.h>

struct RenderConstantsForeign
{
    Q_GADGET
    QML_FOREIGN(RenderConstants)
    QML_NAMED_ELEMENT(RenderConstants) // or QML_ELEMENT
    QML_SINGLETON
    QML_UNCREATABLE("This is just a class with constants")
};

struct GameForeign
{
    Q_GADGET
    QML_FOREIGN(Game)
    QML_NAMED_ELEMENT(Game) // or QML_ELEMENT
    QML_SINGLETON
    QML_UNCREATABLE("This is just a class with constants")
};
