#include "Graph3.h"
#include <algorithm>

Graph3::Graph3(const std::vector<std::vector<int>>& g2_adjacency,
    const std::vector<char>& g2_vertex_types)
    : Graph(g2_adjacency.size()) {
    adjacency_list = g2_adjacency;
    vertex_types = g2_vertex_types;
    cycle_components.resize(number_of_vertices);
}

std::vector<std::vector<int>> Graph3::get_cycle_components() const {
    return cycle_components;
}

std::vector<int> Graph3::find_cycle() {
    std::vector<int> cycle;
    std::vector<bool> visited(number_of_vertices, false);
    std::vector<int> stack;

    for (int v = 0; v < number_of_vertices; ++v) {
        if (!visited[v]) {
            if (dfs_cycle(v, visited, stack, cycle)) {
                return cycle;
            }
        }
    }

    return {};
}

bool Graph3::dfs_cycle(int vertex, std::vector<bool>& visited,
    std::vector<int>& stack, std::vector<int>& cycle) {
    visited[vertex] = true;
    stack.push_back(vertex);

    for (int u : adjacency_list[vertex]) {
        auto it = std::find(stack.begin(), stack.end(), u);
        if (it != stack.end()) {
            cycle.insert(cycle.end(), it, stack.end());
            return true;
        }
        if (!visited[u] && dfs_cycle(u, visited, stack, cycle)) {
            return true;
        }
    }

    stack.pop_back();
    return false;
}

void Graph3::remove_cycles() {
    while (true) {
        std::vector<int> cycle = find_cycle();
        if (cycle.empty()) break;

        int new_vertex = number_of_vertices++;
        adjacency_list.resize(number_of_vertices);
        vertex_types.push_back('v');

        cycle_components.push_back(cycle);

        for (int vi : cycle) {
            for (int u = 0; u < number_of_vertices - 1; ++u) {
                if (u != new_vertex) {
                    auto it = std::find(adjacency_list[u].begin(), adjacency_list[u].end(), vi);
                    if (it != adjacency_list[u].end()) {
                        adjacency_list[u].erase(it);
                        adjacency_list[u].push_back(new_vertex);
                    }
                }
            }

            for (int u : adjacency_list[vi]) {
                if (u != new_vertex && std::find(cycle.begin(), cycle.end(), u) == cycle.end()) {
                    adjacency_list[new_vertex].push_back(u);
                }
            }
        }

        for (int u = 0; u < number_of_vertices - 1; ++u) {
            adjacency_list[u].erase(
                std::remove_if(adjacency_list[u].begin(), adjacency_list[u].end(),
                    [&](int v) { return std::find(cycle.begin(), cycle.end(), v) != cycle.end(); }),
                adjacency_list[u].end());
        }

        for (int vi : cycle) {
            adjacency_list[vi].clear();
        }
    }
}
