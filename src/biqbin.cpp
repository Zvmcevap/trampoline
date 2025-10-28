#include "pyspdlog.cpp"
#include "biqbin.hpp"

Biqbin::Biqbin(std::shared_ptr<DataGetterBase> dg, logger::Logger &py_logger)
    : m_data_getter(std::move(dg)), m_py_logger(py_logger) , m_console_logger(py_logger.get_underlying_logger()), m_heuristic_count(0) {};

Biqbin::~Biqbin() = default;

py::dict Biqbin::compute(const std::string &instance_path, const py::dict &params)
{
    // logging_bridge::log_to_python("warning", )
    set_rank_and_print();
    m_console_logger->warn("CPP - Biqbin::compute() started,"
                          "\nparams: " +
                          py::str(py::cast<py::object>(params)).cast<std::string>());
    m_data_getter->read_file(instance_path);

    // heuristic
    BabNode node;
    std::vector<int> x;
    double heur_res = wrapped_heuristic(m_SP, m_PP, node, x);

    // Return result
    py::dict result;
    result["heuristic_result"] = heur_res;
    m_console_logger->debug("CPP - Biqbin::compute() ended, returning: " + py::str(result).cast<std::string>());

    return result;
}

void Biqbin::set_rank_and_print() 
{
    MPI_Comm_rank(MPI_COMM_WORLD, &m_rank);
    MPI_Comm_size(MPI_COMM_WORLD, &m_size);

    m_console_logger->critical("CPP - size = {}; rank = {}", m_rank, m_size);
}