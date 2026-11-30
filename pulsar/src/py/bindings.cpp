#include "../core/env/BatchedEnvironment.h"
#include "nanobind/nanobind.h"
#include "nanobind/ndarray.h"
#include "nanobind/stl/filesystem.h"
#include "nanobind/stl/string.h"

namespace nb = nanobind;

NB_MODULE(pulsar_py, m)
{
    m.doc() = "Bindings for pulsar";

    nb::class_<pulsar::BatchedEnvironment>(m, "BatchedEnvironment")
        .def(
            nb::init<const std::string&, const std::filesystem::path&, std::size_t, std::uint32_t, float>(),
            nb::arg("batchName"),
            nb::arg("resourcePath"),
            nb::arg("batchSize"),
            nb::arg("numThreads"),
            nb::arg("fixedDeltaTime")
        )
        .def("stepAll", &pulsar::BatchedEnvironment::stepAll, nb::call_guard<nb::gil_scoped_release>())
        .def("numBatches", &pulsar::BatchedEnvironment::getNumBatches)
        .def("batchSize", &pulsar::BatchedEnvironment::getBatchSize)
        .def_static("agentsPerEnv", &pulsar::BatchedEnvironment::getAgentsPerEnv)
        .def_prop_ro(
            "observations", [](pulsar::BatchedEnvironment& self) {
                constexpr std::size_t observationDimensions = sizeof(pulsar::AgentObservation) / sizeof(float);
                const std::size_t totalAgents = self.getNumBatches() * self.getBatchSize() * pulsar::BatchedEnvironment::getAgentsPerEnv();

                const std::array<std::size_t, 2> shape = {totalAgents, observationDimensions};

                return nb::ndarray<nb::pytorch, float, nb::ndim<shape.size()>, nb::c_contig, nb::device::cpu>(
                    self.getObservationsSpan().data(),
                    shape.size(),
                    shape.data(),
                    nb::handle()
                );
            },
            nb::keep_alive<0, 1>()
        );
}