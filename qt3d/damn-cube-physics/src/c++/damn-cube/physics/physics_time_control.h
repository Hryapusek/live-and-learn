#pragma once

#include <Jolt/Jolt.h>
#include <Jolt/Math/Quat.h>
#include <Jolt/Math/Vec3.h>

struct Body {
  JPH::Vec3 position;
  JPH::Quat rotation;
};

struct WorldState {
  Body cube;
};

class PhysicsTimeControl {
  public:
    PhysicsTimeControl(double updateFrequency);

    void step(double dt);

  private:
    double m_simulationStepMs;
    double m_currentTimeMs;
};
