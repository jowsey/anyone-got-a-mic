#pragma once

#include "../BatchedEnvironment.h"
#include "flecs.h"

namespace pulsar::Systems
{
    class Observations
    {
    public:
        static void Register(const flecs::world& world, std::span<AgentObservation> batchObservations);
    };
}
