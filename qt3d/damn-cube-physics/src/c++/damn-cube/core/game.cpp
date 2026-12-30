#include <damn-cube/core/game.h>

#include <QVector3D>

#include <Jolt/Physics/Body/BodyCreationSettings.h>
#include <Jolt/Physics/Collision/Shape/BoxShape.h>
#include <Jolt/Math/MathTypes.h>

#include <qvectornd.h>
#include <spdlog/spdlog.h>

Game::Game()
{
}

void Game::step(double dt)
{
  m_world.step(dt);

  const auto& state = m_world.state();

  m_cubeState.setPosition(QVector3D(state.cube.position.GetX(), state.cube.position.GetY(), state.cube.position.GetZ()));
  m_cubeState.setRotation(QQuaternion(state.cube.rotation.GetW(), state.cube.rotation.GetX(), state.cube.rotation.GetY(), state.cube.rotation.GetZ()));
}
