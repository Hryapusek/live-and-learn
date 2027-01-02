#pragma once

#include <Jolt/Jolt.h>

struct Body {
  JPH::Vec3 position;
  JPH::Quat rotation;
};

struct WorldState {
  Body cube;
};
