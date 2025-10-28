#pragma once

#include <string>
#include <pybind11/pybind11.h>
#include <pybind11/numpy.h>

namespace py = pybind11;

class DataGetterBase
{
protected:
public:
    std::string m_filename;
    py::array_t<double> m_adj_matrix;
    int m_adj_n;

    DataGetterBase() = default;
    virtual ~DataGetterBase() = default;

    virtual py::array_t<double> read_file(const std::string &problem_instance_path) = 0;
    virtual std::string problem_instance_name() const { return m_filename; };
    virtual py::array_t<double> problem_instance() const { return m_adj_matrix; };
};

class DataGetterMaxCutDefault : public DataGetterBase
{
public:
    DataGetterMaxCutDefault() = default;
    virtual ~DataGetterMaxCutDefault() override = default;
    py::array_t<double> read_file(const std::string &problem_instance) override;
    py::array_t<double> problem_instance() const override;
    std::string problem_instance_name() const override;
};

class PyDataGetterBase : public DataGetterBase, public py::trampoline_self_life_support
{
public:
    using DataGetterBase::DataGetterBase; // inherit constructors
    py::array_t<double> read_file(const std::string &problem_instance_path) override;
    std::string problem_instance_name() const override;
    py::array_t<double> problem_instance() const override;
};

class PyDataGetterMaxCutDefault : public DataGetterMaxCutDefault, public py::trampoline_self_life_support
{
public:
    using DataGetterMaxCutDefault::DataGetterMaxCutDefault;
    py::array_t<double> read_file(const std::string &problem_instance_path) override;
    std::string problem_instance_name() const override;
    py::array_t<double> problem_instance() const override;
};