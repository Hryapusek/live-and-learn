#pragma once

#include <damn-cube/core/cube/cube_control_input.h>
#include <damn-cube/core/cube/cube_state.h>


constexpr double meters_per_second = 2;
constexpr double speed_up_k = 1.5;
constexpr double deg_per_second = 90;

class CubeControl {
  public:
    void step(double dt, const CubeControlInput& input, CubeState &state);
};
