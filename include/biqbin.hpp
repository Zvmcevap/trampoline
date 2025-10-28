#pragma once

#include <string>
#include <memory>
#include <mpi.h>
#include <pybind11/pybind11.h>
#include <pybind11/numpy.h>
#include <pybind11/stl.h>

#include "spdlog/spdlog.h"
#include "pyspdlog.hpp"
#include "data_getter/data_getter.hpp"

struct Problem
{
    std::vector<double> L; // Objective matrix
    int n;                 // size of L
    int NIneq;             // number of triangle inequalities
    int NPentIneq;         // number of pentagonal inequalities
    int NHeptaIneq;        // number of heptagonal inequalities
    int bundle;            // size of bundle
};

struct BabNode
{
    std::vector<int> xfixed;     // 0-1 vector specifying which nodes are fixed
    std::vector<int> solution;   // 0-1 solution vector
    std::vector<double> fracsol; // fractional vector obtained from primal matrix X (last column except last element)
                                 // from bounding routine. Used for determining the next branching variable.
    int level;                   // level (depth) of the node in B&B tree
    double upper_bound;          // upper bound on solution value of max-cut, i.e. MC <= upper_bound.
                                 // Used for determining the next node in priority queue.
};

namespace py = pybind11;

class Biqbin
{
private:
    Problem m_SP;
    Problem m_PP;
    int m_rank;
    int m_size;
    std::shared_ptr<DataGetterBase> m_data_getter;
    logger::Logger m_py_logger;
    std::shared_ptr<spdlog::logger> m_console_logger;
    
    double wrapped_heuristic(Problem &SP, Problem &PP, BabNode &node, std::vector<int> &x);
    void set_rank_and_print();
    
public:
    Biqbin(std::shared_ptr<DataGetterBase> dg, logger::Logger& py_logger);
    virtual ~Biqbin();

    int m_heuristic_count;
    std::shared_ptr<DataGetterBase> get_data_getter() { return m_data_getter; }
    logger::Logger& get_console_logger() { return m_py_logger; }
    py::dict compute(const std::string &instance_path, const py::dict &params);
    virtual double run_heuristic();
};
