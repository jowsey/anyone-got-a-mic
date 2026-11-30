#include "Observations.h"

#include "../components/AgentId.h"
#include "../components/EnvironmentId.h"
#include "../components/Transform.h"
#include "spdlog/spdlog.h"

void pulsar::Systems::Observations::Register(const flecs::world& world, std::span<AgentObservation> batchObservations)
{
    world.system<const Components::EnvironmentId, const Components::AgentId, const Components::Transform>("ObservationsSystem")
        .kind(flecs::PostUpdate)
        .each([batchObservations](const flecs::entity e, const Components::EnvironmentId envId, const Components::AgentId agentId, const Components::Transform& transform) {
            const auto offset = envId.envId * BatchedEnvironment::getAgentsPerEnv() + agentId.agentId;

            if (offset < batchObservations.size())
            {
                auto& obs = batchObservations[offset];
                const auto pos = transform.getWorldPosition();
                const auto rot = transform.getWorldRotation();
                const auto forward = rot * glm::vec3{0.0f, 0.0f, -1.0f};

                obs.position = {pos.x, pos.y, pos.z};
                obs.forward = {forward.x, forward.y, forward.z};
            }
            else
            {
                spdlog::error("ObservationsSystem: Invalid agent offset {} for entity {}! (envId {}, agentId {}), observations size {}", offset, e.name().c_str(), envId.envId, agentId.agentId, batchObservations.size());
            }
        });
}