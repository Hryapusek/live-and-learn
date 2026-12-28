#include <damn-cube/core/game.h>
#include <QVector3D>
#include <spdlog/spdlog.h>

Game::Game() {
  m_cubeState.setPosition(QVector3D(0, 0.5, 0));
}

void Game::step(double dt) {
  m_cubeController.step(dt, m_cubeInputHandler.input(), m_cubeState);
}

