#pragma once

#include <damn-cube/physics/state.h>

WorldState interpolate(WorldState const& previous_state, WorldState const& current_state, double alpha);
