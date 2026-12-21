#pragma once

#include <QQuick3DGeometry>
#include <QtQml/qqmlregistration.h>

class PlaneGeometry : public QQuick3DGeometry
{
    Q_OBJECT
    QML_ELEMENT

public:
    PlaneGeometry();

private:
    void buildGeometry();
};