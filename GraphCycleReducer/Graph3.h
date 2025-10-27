#pragma once
#include "Graph.h"
#include <vector>

class Graph3 : public Graph {
private:
    std::vector<std::vector<int>> cycle_components;

public:
    Graph3(const std::vector<std::vector<int>>& g2_adjacency,
        const std::vector<char>& g2_vertex_types);

    std::vector<std::vector<int>> get_cycle_components() const;

    std::vector<int> find_cycle();

    bool dfs_cycle(int vertex, std::vector<bool>& visited,
        std::vector<int>& stack, std::vector<int>& cycle);

    void remove_cycles();
};
