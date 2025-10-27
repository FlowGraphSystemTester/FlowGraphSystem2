#pragma once
#include "Graph.h"
#include <vector>

class Graph1 : public Graph {
public:
    explicit Graph1(int number_of_vertices);

    void find_paths(int start, int current, std::vector<int>& path,
        std::vector<std::vector<int>>& paths, std::vector<bool>& visited);

    std::vector<std::vector<int>> generate_paths();
};
