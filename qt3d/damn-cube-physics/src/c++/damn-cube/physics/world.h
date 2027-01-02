#pragma once

#include <optional>

#include <damn-cube/physics/prelude.h>
#include <damn-cube/physics/physics_time_control.h>
#include <damn-cube/physics/state.h>

class World
{
 public:
  World();
  
  void step(double dt);

  WorldState state();

 private:
  static unsigned int num_threads() {
    if (std::thread::hardware_concurrency() > 1) {
      return std::thread::hardware_concurrency() - 1;
    }

    return 2;
  }

  void init_objects();
  std::function<void(double)> make_step_function();

  // step should not be called is current object is destroyed
  PhysicsTimeControl m_timeControl;
  std::optional<WorldState> m_prevState;
  std::optional<WorldState> m_latestState;

  JPH::TempAllocatorImpl temp_allocator = JPH::TempAllocatorImpl(10 * 1'024 * 1'024);
  JPH::JobSystemThreadPool job_system = JPH::JobSystemThreadPool(
    JPH::cMaxPhysicsJobs,
    JPH::cMaxPhysicsBarriers,
    num_threads()
  );
  BPLayerInterfaceImpl m_bpLayerInterface;
  ObjectVsBroadPhaseLayerFilterImpl m_objectVsBpFilter;
  ObjectLayerPairFilterImpl m_objectPairFilter;
  JPH::PhysicsSystem physics_system;

  JPH::BodyID m_floorBodyId;
  JPH::BodyID m_cubeBodyId;
};
