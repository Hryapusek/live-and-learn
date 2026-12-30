#pragma once

#include <damn-cube/physics/prelude.h>

#include <Jolt/Jolt.h>
#include <Jolt/RegisterTypes.h>
#include <Jolt/Core/Factory.h>
#include <Jolt/Core/TempAllocator.h>
#include <Jolt/Core/JobSystemThreadPool.h>
#include <Jolt/Physics/PhysicsSystem.h>
#include "physics/physics_time_control.h"

class World
{
 public:
  World();
  
  void step(double dt);

  WorldState const& state();

 private:
  void init_objects();

  WorldState m_latestState;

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
