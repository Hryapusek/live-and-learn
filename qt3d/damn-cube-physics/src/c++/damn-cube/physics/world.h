#pragma once

#include <damn-cube/physics/prelude.h>

#include <Jolt/Jolt.h>
#include <Jolt/RegisterTypes.h>
#include <Jolt/Core/Factory.h>
#include <Jolt/Core/TempAllocator.h>
#include <Jolt/Core/JobSystemThreadPool.h>
#include <Jolt/Physics/PhysicsSystem.h>

#include <damn-cube/physics/physics_time_control.h>
#include <optional>

struct Body {
  JPH::Vec3 position;
  JPH::Quat rotation;
};

struct WorldState {
  Body cube;
};

class World
{
 public:
  World();
  
  void step(double dt);

  WorldState const& state();

 private:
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
    std::thread::hardware_concurrency() - 1
  );
  JPH::PhysicsSystem physics_system;
  BPLayerInterfaceImpl m_bpLayerInterface;
  ObjectVsBroadPhaseLayerFilterImpl m_objectVsBpFilter;
  ObjectLayerPairFilterImpl m_objectPairFilter;

  JPH::BodyID m_floorBodyId;
  JPH::BodyID m_cubeBodyId;
};
