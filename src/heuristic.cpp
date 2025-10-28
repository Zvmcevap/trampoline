
#include <iostream>
#include "biqbin.hpp"


double Biqbin::wrapped_heuristic(Problem &SP, Problem &PP, BabNode &node, std::vector<int> &x) 
{
    m_heuristic_count++;
    m_console_logger->debug("CPP - Bqibin::wrapped_heuristic() start; heur_count = {}", m_heuristic_count);
    // logging_bridge::log_to_python("debug", "CPP - Biqbin::wrapped_heuristic() start");
    double value = run_heuristic();
    // logging_bridge::log_to_python("debug", "CPP - Biqbin::wrapped_heuristic() end; value received = " + std::to_string(value));
    m_console_logger->debug("CPP - Biqibin::wrapped_heuristic() end; heur value = {}", value);

    return value;
}

double Biqbin::run_heuristic() 
{
    // logging_bridge::log_to_python("debug", "CPP - Biqbin::run_heuristic()");
    m_console_logger->debug("CPP - Bigbin::run_heuristic()");
    return 5.0;
}