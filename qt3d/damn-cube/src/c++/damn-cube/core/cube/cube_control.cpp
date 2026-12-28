#include <damn-cube/core/cube/cube_control.h>
#include <qvectornd.h>
#include <spdlog/spdlog.h>

void CubeControl::step(double dt, const CubeControlInput& input, CubeState &state) {
  const auto localForward = QVector3D(0, 0, -1);

  if (input.left && input.right) {

  } else if (input.left) {
    const auto deg_dt = deg_per_second * dt;
    const auto rotation = QQuaternion::fromAxisAndAngle(QVector3D(0, 1, 0), deg_dt);
    state.setRotation((rotation * state.rotation()).normalized());
  } else if (input.right) {
    const auto deg_dt = deg_per_second * dt;
    const auto rotation = QQuaternion::fromAxisAndAngle(QVector3D(0, 1, 0), -deg_dt);
    state.setRotation((rotation * state.rotation()).normalized());
  }

  if (input.forward && input.backward) {

  } else if (input.forward) {
    const auto coef = input.speed_up ? speed_up_k : 1;
    const auto position_dt = state.rotation().rotatedVector(localForward) * meters_per_second * dt * coef;
    state.setPosition(state.position() + position_dt);
  } else if (input.backward) {
    const auto coef = input.speed_up ? speed_up_k : 1;
    const auto position_dt = -state.rotation().rotatedVector(localForward) * meters_per_second * dt * coef;
    state.setPosition(state.position() + position_dt);
  }
}
