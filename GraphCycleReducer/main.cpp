#include <iostream>
#include <vector>
#include "Graph1.h"
#include "Graph2.h"
#include "Graph3.h"

void read_graph(Graph1& g1) {
    int num_vertices, num_edges;
    std::cin >> num_vertices >> num_edges;
    g1 = Graph1(num_vertices);
    for (int i = 0; i < num_edges; ++i) {
        int from, to;
        std::cin >> from >> to;
        g1.add_edge(from, to);
    }
}

void print_graph(const std::vector<std::vector<int>>& adjacency_list, const std::vector<char>& vertex_types) {
    int v_counter = 0;
    std::vector<int> v_mapping(adjacency_list.size(), -1);

    for (size_t i = 0; i < adjacency_list.size(); ++i) {
        if (vertex_types[i] == 'v') {
            v_mapping[i] = v_counter++;
        }
    }

    for (size_t i = 0; i < adjacency_list.size(); ++i) {
        if (vertex_types[i] == 's' || vertex_types[i] == 't') {
            std::cout << vertex_types[i] << ": ";
        }
        else if (vertex_types[i] == 'v') {
            std::cout << "v" << v_mapping[i] << ": ";
        }
        else {
            std::cout << "p" << i << ": ";
        }

        for (int neighbor : adjacency_list[i]) {
            if (vertex_types[neighbor] == 's' || vertex_types[neighbor] == 't') {
                std::cout << vertex_types[neighbor] << " ";
            }
            else if (vertex_types[neighbor] == 'v') {
                std::cout << "v" << v_mapping[neighbor] << " ";
            }
            else {
                std::cout << "p" << neighbor << " ";
            }
        }
        std::cout << std::endl;
    }
}

int main() {
    Graph1 g1(0);
    read_graph(g1);

    std::vector<std::vector<int>> paths = g1.generate_paths();

    Graph2 g2(paths.size());
    g2.create_edges(paths, g1.get_adjacency_list());

    Graph3 g3(g2.get_adjacency_list(), g2.get_vertex_types());
    g3.remove_cycles();

    std::cout << "G2:" << std::endl;
    print_graph(g2.get_adjacency_list(), g2.get_vertex_types());

    std::cout << "G3:" << std::endl;
    print_graph(g3.get_adjacency_list(), g3.get_vertex_types());

    std::cout << "v components:" << std::endl;
    print_graph(g3.get_cycle_components(), g3.get_vertex_types());

    std::cout << "Paths:" << std::endl;
    for (const auto& path : paths) {
        if (path.size() > 1) {
            for (int node : path) {
                std::cout << node << " ";
            }
            std::cout << std::endl;
        }
    }

    return 0;
}
