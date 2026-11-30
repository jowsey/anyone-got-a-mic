#pragma once
#include <thread>
#include <vector>

#include "../renderer/MeshData.h"
#include "../renderer/TextureData.h"
#include "box3d/id.h"
#include "flecs.h"
#include "flecs/addons/cpp/world.hpp"

#include <barrier>
#include <filesystem>
#include <optional>
#include <unordered_map>

namespace pulsar
{
    struct AgentObservation
    {
        std::array<float, 3> position;
        std::array<float, 3> forward;
    };

    struct ThreadBatch
    {
        flecs::world sharedWorld;
        std::vector<flecs::entity> envRoots;
        std::vector<b3WorldId> b3WorldIds;
        std::span<AgentObservation> agentObservations;

        std::jthread worker;
    };

    class BatchedEnvironment
    {
        std::string name;
        std::vector<AgentObservation> agentObservations;
        std::vector<ThreadBatch> threadBatches;

        std::size_t numBatches;
        std::size_t batchSize;

        std::filesystem::path resourcePath;

        std::barrier<> jobsAvailableBarrier;
        std::barrier<> workDoneBarrier;

        inline static std::unordered_map<std::size_t, Renderer::MeshData> meshCache;
        inline static std::unordered_map<std::size_t, Renderer::TextureData> textureCache;

        inline static std::mutex meshCacheMutex{};
        inline static std::mutex textureCacheMutex{};

        static constexpr std::uint32_t TeamSize = 5;

      public:
        explicit BatchedEnvironment(const std::string& batchName, const std::filesystem::path& resourcePath, std::size_t batchSize, std::uint32_t numThreads, float fixedDeltaTime);
        ~BatchedEnvironment();

        void stepAll();

        [[nodiscard]] const std::vector<ThreadBatch>& getThreadBatches() const;
        [[nodiscard]] const ThreadBatch& getThreadBatch(std::size_t index) const;

        [[nodiscard]] std::size_t getNumBatches() const;
        [[nodiscard]] std::size_t getBatchSize() const;
        [[nodiscard]] static std::size_t getAgentsPerEnv();

        [[nodiscard]] std::span<AgentObservation> getObservationsSpan() noexcept;

        static flecs::entity createWorldObject(const std::string& name, const flecs::entity& parent);
        static flecs::entity createEnvObject(const std::string& name, const flecs::entity& parent);
        static std::optional<flecs::entity> buildPrefabFromAsset(const std::filesystem::path& path, const flecs::world& world);

        static const Renderer::TextureData* getCachedTexture(std::size_t hash);
        static const Renderer::MeshData* getCachedMesh(std::size_t hash);
    };
}
