#pragma once
#include "Graph.h"
#include <vector>

class Graph2 : public Graph {
public:
    explicit Graph2(int number_of_vertices);

    std::vector<int> bfs_shortest_path(int start, int end,
        const std::vector<std::vector<int>>& graph);

    std::vector<int> unite_paths(const std::vector<int>& path_i,
        const std::vector<int>& path_j,
        const std::vector<std::vector<int>>& graph);

    void create_edges(const std::vector<std::vector<int>>& paths,
        const std::vector<std::vector<int>>& g1_adj);
};
