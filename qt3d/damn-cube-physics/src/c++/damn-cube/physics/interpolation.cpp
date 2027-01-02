#include <damn-cube/physics/interpolation.h>

#include <stdexcept>

#include <spdlog/spdlog.h>

#include <Jolt/Jolt.h>
#include <Jolt/Math/Quat.h>
#include <Jolt/Math/Vec3.h>

namespace
{
  auto lerp(JPH::Vec3Arg a, JPH::Vec3Arg b, float t) -> JPH::Vec3 { return a + (b - a) * t; }
}  // namespace

WorldState interpolate(
  WorldState const& previous_state,
  WorldState const& current_state,
  double alpha
)
{
  if(alpha <= 0 or alpha > 1) {
    spdlog::critical("got alpha {} for interpolation that is not in bounds (0, 1]", alpha);
    throw std::runtime_error("go fix your stupid program");
  }
  WorldState interpolated;
  interpolated.cube
    .position = lerp(previous_state.cube.position, current_state.cube.position, alpha);
  interpolated.cube.rotation = previous_state.cube.rotation
                                 .SLERP(current_state.cube.rotation, alpha);
  return interpolated;
}
