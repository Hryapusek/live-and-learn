#pragma once

#include <QObject>
#include <QVector3D>
#include <QQuaternion>
#include <QtQml/qqmlregistration.h>
#include <spdlog/spdlog.h>

class CubeState : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_UNCREATABLE("Owned by Game")

    Q_PROPERTY(QVector3D position READ position
               NOTIFY positionChanged FINAL)

    Q_PROPERTY(QQuaternion rotation READ rotation
               NOTIFY rotationChanged FINAL)

public:
    using QObject::QObject;

    QVector3D position() const { return m_position; }
    QQuaternion rotation() const { return m_rotation; }

    void setPosition(const QVector3D& position)
    {
        if (m_position == position)
            return;

        m_position = position;
        emit positionChanged();
    }

    void setRotation(const QQuaternion& rotation)
    {
        if (m_rotation == rotation)
            return;

        m_rotation = rotation;
        emit rotationChanged();
    }

signals:
    void positionChanged();
    void rotationChanged();

private:
    QVector3D m_position;
    QQuaternion m_rotation;
};
