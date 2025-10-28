#include "biqbin.hpp"
#include "spdlog/spdlog.h"

class PyBiqbin : public Biqbin, public py::trampoline_self_life_support
{
public:
    using Biqbin::Biqbin; // inherit constructors
    double run_heuristic() override
    {
        // Could put heurcount++ here
        PYBIND11_OVERRIDE(
            double,       // Return type
            Biqbin,       // Parent class
            run_heuristic // Name of function
        );
    }
};

PYBIND11_MODULE(biqbin, m)
{
    py::classh<Biqbin, PyBiqbin>(m, "Biqbin")
        .def(py::init<std::shared_ptr<DataGetterBase>, logger::Logger&>())
        .def("compute", &Biqbin::compute)
        .def("run_heuristic", &Biqbin::run_heuristic)
        .def_readonly("heur_count", &Biqbin::m_heuristic_count)
        .def_property_readonly("data_getter", &Biqbin::get_data_getter, py::return_value_policy::reference)
        .def_property_readonly("console_logger", &Biqbin::get_console_logger, py::return_value_policy::reference);


    py::classh<DataGetterBase, PyDataGetterBase>(m, "DataGetterBase", "Abstract Base for Biqbin data getters.")
        .def(py::init())
        .def("read_file", &DataGetterBase::read_file)
        .def("problem_instance", &DataGetterBase::problem_instance)
        .def("problem_instance_name", &DataGetterBase::problem_instance_name)
        .def_readwrite("filename", &DataGetterBase::m_filename)
        .def_readwrite("adj_matrix", &DataGetterBase::m_adj_matrix)
        .def_readwrite("adj_n", &DataGetterBase::m_adj_n);

    py::classh<DataGetterMaxCutDefault, DataGetterBase, PyDataGetterMaxCutDefault>(m, "DataGetterMaxCutDefault")
        .def(py::init<>())
        .def("read_file", &DataGetterMaxCutDefault::read_file)
        .def("problem_instance_name", &DataGetterMaxCutDefault::problem_instance_name)
        .def("problem_instance", &DataGetterMaxCutDefault::problem_instance);
}
