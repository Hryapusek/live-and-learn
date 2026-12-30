#pragma once

#include <QObject>
#include <QtQml/qqmlregistration.h>

#include <damn-cube/core/cube/cube_control_input.h>

class CubeInputHandler : public QObject {
    Q_OBJECT
    QML_ELEMENT
    QML_UNCREATABLE("Owned by Game")

public:
    using QObject::QObject;

    Q_INVOKABLE void setForward(bool value) {
        m_input.forward = value;
    }

    Q_INVOKABLE void setBackward(bool value) {
        m_input.backward = value;
    }

    Q_INVOKABLE void setLeft(bool value) {
        m_input.left = value;
    }

    Q_INVOKABLE void setRight(bool value) {
        m_input.right = value;
    }

    Q_INVOKABLE void setSpeedUp(bool value) {
        m_input.speed_up = value;
    }

    Q_INVOKABLE void clear() {
        m_input = {};
    }

    CubeControlInput input() const noexcept {
        return m_input;
    }

private:
    CubeControlInput m_input;
};
