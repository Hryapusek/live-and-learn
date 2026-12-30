#pragma once

#include <Jolt/Jolt.h>
#include <Jolt/Math/Quat.h>
#include <Jolt/Math/Vec3.h>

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

    double m_currentTimeMs{0};
    double m_currentFrameTimeMs{0};
};
