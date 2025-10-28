#include <stdio.h>
#include <stdexcept>
#include <vector>
#include <string>

#include "data_getter/data_getter.hpp"

py::array_t<double> DataGetterMaxCutDefault::problem_instance() const
{
    return m_adj_matrix;
};

std::string DataGetterMaxCutDefault::problem_instance_name() const
{
    return m_filename;
};

py::array_t<double> DataGetterMaxCutDefault::read_file(const std::string &instance)
{
    // open input file
    FILE *f = fopen(instance.data(), "r");
    if (f == NULL)
    {
        throw std::runtime_error("Error opening input file: " + instance);
    }

    int num_vertices;
    int num_edges;

    if (fscanf(f, "%d %d \n", &num_vertices, &num_edges) != 2)
    {
        throw std::runtime_error("Problem reading number of vertices and edges");
    }
    if (num_vertices <= 0)
    {
        throw std::runtime_error("Number of vertices has to be positive");
    }

    // OUTPUT information on instance
    // logging_bridge::log_to_python(
    //     "info",
    //     "Input file: " + instance +
    //     "\nGraph has " + std::to_string(num_vertices) +  // notice the space after 'has'
    //     " vertices and " + std::to_string(num_edges) + " edges.\n"
    // );
    
    // read edges and store them in matrix Adj
    // NOTE: last node is fixed to 0
    int i, j;
    double weight;

    // Adjacency matrix adj: allocate and set to 0
    std::vector<double> adj(num_vertices * num_vertices, 0.0);

    for (int edge = 0; edge < num_edges; ++edge)
    {

        if (fscanf(f, "%d %d %lf \n", &i, &j, &weight) != 3)
        {
            throw std::runtime_error("Problem reading edges of the graph!");
        }

        if ((i < 1 || i > num_vertices) || (j < 1 || j > num_vertices))
        {
            throw std::runtime_error("Problem with edge. Vertex not in range!");
        }

        int int_test = (int)weight;
        if ((double)int_test != weight)
        {
            throw std::runtime_error("Edge weight value error! All edge weights need to be integers!");
        }

        adj[num_vertices * (j - 1) + (i - 1)] = weight;
        adj[num_vertices * (i - 1) + (j - 1)] = weight;
    }

    fclose(f);

    // Convert vector to NumPy array
    m_adj_n = num_vertices;
    m_filename = instance;

    py::array_t<double> result(
        {num_vertices, num_vertices},                    // shape
        {sizeof(double) * num_vertices, sizeof(double)}, // strides
        adj.data()                                       // data pointer
    );

    m_adj_matrix = result;
    return result;
}