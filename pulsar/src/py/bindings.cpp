#include "../core/env/BatchedEnvironment.h"
#include "nanobind/nanobind.h"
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
        // .def_ro()
        .def("stepAll", &pulsar::BatchedEnvironment::stepAll, nb::call_guard<nb::gil_scoped_release>());
}