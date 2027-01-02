#include <damn-cube/physics/physics_time_control.h>
#include <spdlog/spdlog.h>

PhysicsTimeControl::PhysicsTimeControl(
  double updateFrequency,
  std::function<void(double)> step_function
)
  : m_simulationStepSec(1.0 / updateFrequency)
  , m_step_function(std::move(step_function))
{}

void PhysicsTimeControl::step(double dt)
{
  m_currentFrameTimeSec += dt;

  while(m_currentTimeSec < m_currentFrameTimeSec) {
    step();
  }
}

double PhysicsTimeControl::interpolation_coefficient() {
  return 1.0 - (m_currentTimeSec - m_currentFrameTimeSec) / m_simulationStepSec;
}

void PhysicsTimeControl::step()
{
  if(! m_step_function) {
    spdlog::critical("Bitch you forgot to setup the step function");
    return;
  }

  m_step_function(m_simulationStepSec);
  m_currentTimeSec += m_simulationStepSec;
}
