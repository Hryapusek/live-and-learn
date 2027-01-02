#pragma once

#include <functional>

class PhysicsTimeControl {
  public:
    PhysicsTimeControl(double updateFrequency, std::function<void(double)> step_function);

    void step(double dt);

    /// @return (0..1] value
    double interpolation_coefficient();

  private:
    void step();

    double m_simulationStepSec;
    std::function<void(double)> m_step_function;

    double m_currentTimeSec{0};
    double m_currentFrameTimeSec{0};
};
