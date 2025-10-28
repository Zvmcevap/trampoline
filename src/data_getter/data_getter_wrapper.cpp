#include <pybind11/pybind11.h>
#include <pybind11/numpy.h>

#include "data_getter/data_getter.hpp"

py::array_t<double> PyDataGetterBase::read_file(const std::string &problem_instance_path)
{
    PYBIND11_OVERRIDE_PURE(
        py::array_t<double>,  // Return type
        DataGetterBase,       // Parent class
        read_file,            // Name of function
        problem_instance_path // Arguments
    );
}
std::string PyDataGetterBase::problem_instance_name() const
{
    PYBIND11_OVERRIDE_PURE(
        std::string,          // Return type
        DataGetterBase,       // Parent class
        problem_instance_name // Name of function
    );
}
py::array_t<double> PyDataGetterBase::problem_instance() const
{
    PYBIND11_OVERRIDE_PURE(
        py::array_t<double>, // Return type
        DataGetterBase,      // Parent class
        problem_instance     // Name of function
    );
}

py::array_t<double> PyDataGetterMaxCutDefault::read_file(const std::string &problem_instance_path)
{
    PYBIND11_OVERRIDE(
        py::array_t<double>,     // Return type
        DataGetterMaxCutDefault, // Parent class
        read_file,               // Name of function
        problem_instance_path    // Arguments
    );
}
std::string PyDataGetterMaxCutDefault::problem_instance_name() const
{
    PYBIND11_OVERRIDE(
        std::string,             // Return type
        DataGetterMaxCutDefault, // Parent class
        problem_instance_name    // Name of function
    );
}
py::array_t<double> PyDataGetterMaxCutDefault::problem_instance() const
{
    PYBIND11_OVERRIDE(
        py::array_t<double>,     // Return type
        DataGetterMaxCutDefault, // Parent class
        problem_instance         // Name of function
    );
}
