#pragma once

#include <QObject>
#include <QVector3D>
#include <QQmlEngine>
#include <QJSEngine>
#include <QtQml/qqmlregistration.h>

#include <Jolt/Jolt.h>
#include <Jolt/RegisterTypes.h>
#include <Jolt/Core/Factory.h>
#include <Jolt/Core/TempAllocator.h>
#include <Jolt/Core/JobSystemThreadPool.h>
#include <Jolt/Physics/PhysicsSystem.h>

#include <damn-cube/core/cube/cube_control.h>
#include <damn-cube/core/cube/cube_input_handler.h>
#include <damn-cube/core/cube/cube_state.h>
#include <damn-cube/physics/prelude.h>
#include <damn-cube/physics/world.h>


class Game : public QObject
{
  Q_OBJECT

  Q_PROPERTY(CubeState* cubeState READ cubeState CONSTANT)
  Q_PROPERTY(CubeInputHandler* cubeInputHandler READ cubeInputHandler CONSTANT)

 public:
  Game();

  Q_INVOKABLE void step(double dt);
  CubeState* cubeState() noexcept { return &m_cubeState; }
  CubeInputHandler* cubeInputHandler() noexcept { return &m_cubeInputHandler; }

 private:
  CubeState m_cubeState;
  CubeControl m_cubeController;
  CubeInputHandler m_cubeInputHandler;
  World m_world;
};
