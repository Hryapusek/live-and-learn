#include <damn-cube/physics/world.h>

#include <Jolt/Physics/Body/BodyCreationSettings.h>
#include <Jolt/Physics/Collision/Shape/BoxShape.h>
#include <Jolt/Math/MathTypes.h>
#include <qvectornd.h>
#include <spdlog/spdlog.h>
#include <stdexcept>

#include <damn-cube/physics/interpolation.h>

World::World()
  : m_timeControl(60, make_step_function())
{
  physics_system
    .Init(1'024, 0, 1'024, 1'024, m_bpLayerInterface, m_objectVsBpFilter, m_objectPairFilter);

  init_objects();
}

void World::init_objects()
{
  using namespace JPH::literals;  // Чтобы работали литералы вроде 0.0_r

  JPH::BodyInterface& body_interface = physics_system.GetBodyInterface();

  // 1. Создаём пол (статичный параллелепипед)
  // В Jolt размеры задаются от центра до грани (half-extents).
  JPH::BoxShapeSettings floor_shape_settings(JPH::Vec3(5.0f, 0.01f, 5.0f));
  JPH::ShapeRefC floor_shape = floor_shape_settings.Create().Get();

  // Ставим центр пола на Y = -1.0, чтобы его верхняя поверхность оказалась ровно на Y = 0.0
  std::random_device rd;
  std::mt19937 gen(rd());

  JPH::BodyCreationSettings floor_settings(
    floor_shape,
    JPH::RVec3(),
    JPH::Quat::sIdentity(),
    JPH::EMotionType::Static,
    Layers::NON_MOVING
  );

  // Добавляем пол в мир (активировать статику не нужно)
  m_floorBodyId = body_interface.CreateAndAddBody(floor_settings, JPH::EActivation::DontActivate);

  // 2. Создаём падающий куб
  // Half-extents Vec3(0.5f, 0.5f, 0.5f) = куб размером 1x1x1 метр.
  // Можно передать форму сразу через new BoxShape(...) — Jolt сам управляет её подсчётом ссылок.
  JPH::BodyCreationSettings cube_settings(
    new JPH::BoxShape(JPH::Vec3(0.5f, 0.5f, 0.5f)),
    JPH::RVec3(0.0_r, 5.0_r, 0.0_r),  // Спавним на высоте 5 метров
    JPH::Quat::sRandom(gen),
    JPH::EMotionType::Dynamic,
    Layers::MOVING
  );

  // 0.0f = no bounce, 1.0f = super bouncy (retains 100% velocity)
  cube_settings.mRestitution = 0.7f;

  // Optional: friction (default is 0.2f)
  cube_settings.mFriction = 0.5f;

  // Добавляем куб в мир и сразу активируем, чтобы на него подействовала гравитация
  m_cubeBodyId = body_interface.CreateAndAddBody(cube_settings, JPH::EActivation::Activate);

  // 3. Оптимизируем дерево поиска столкновений перед первым шагом
  physics_system.OptimizeBroadPhase();
}

void World::step(double dt) { m_timeControl.step(dt); }

WorldState World::state() { 
  if (! m_latestState.has_value()) {
    spdlog::critical("Access of uninitialized value m_latestState detected");
    throw std::runtime_error("Access of uninitialized value m_latestState detected");
  }

  if (m_prevState) {
    return interpolate(*m_prevState, *m_latestState, m_timeControl.interpolation_coefficient());
  }

  return *m_latestState;
}

std::function<void(double)> World::make_step_function()
{
  return std::function<void(double)> {
    [this](double dt) {
      auto new_state = m_latestState.value_or(WorldState{});

      int const collisionSteps = 1;
      physics_system.Update(dt, collisionSteps, &temp_allocator, &job_system);

      // 2. Забираем трансформацию куба, только если он ещё движется (не уснул)
      JPH::BodyInterface& body_interface = physics_system.GetBodyInterface();
      if(body_interface.IsActive(m_cubeBodyId)) {
        new_state.cube.position = body_interface.GetCenterOfMassPosition(m_cubeBodyId);
        new_state.cube.rotation = body_interface.GetRotation(m_cubeBodyId);
      }

      m_prevState = m_latestState;
      m_latestState = new_state;
    }
  };
}
