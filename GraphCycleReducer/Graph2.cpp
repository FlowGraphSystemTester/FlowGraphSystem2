#include "Graph2.h"
#include <queue>
#include <algorithm>

Graph2::Graph2(int number_of_vertices) : Graph(number_of_vertices) {
    vertex_types.resize(number_of_vertices, 'p');
    vertex_types[number_of_vertices - 2] = 's';
    vertex_types[number_of_vertices - 1] = 't';
}

std::vector<int> Graph2::bfs_shortest_path(int start, int end,
    const std::vector<std::vector<int>>& graph) {
    std::vector<int> visited(graph.size(), 0);
    std::vector<int> from(graph.size(), -1);
    std::queue<int> q;

    visited[start] = 1;
    q.push(start);

    while (!q.empty()) {
        int v = q.front();
        q.pop();

        for (int to : graph[v]) {
            if (!visited[to]) {
                visited[to] = 1;
                from[to] = v;
                q.push(to);

                if (to == end) {
                    std::vector<int> path;
                    for (int x = end; x != -1; x = from[x]) {
                        path.push_back(x);
                    }
                    std::reverse(path.begin(), path.end());
                    return path;
                }
            }
        }
    }
    return {};
}

std::vector<int> Graph2::unite_paths(const std::vector<int>& path_i,
    const std::vector<int>& path_j,
    const std::vector<std::vector<int>>& graph) {
    std::vector<int> united_paths;
    int overlap_length = 0;

    for (size_t i = 0; i < path_i.size(); ++i) {
        bool match = true;
        for (size_t j = 0; j + i < path_i.size() && j < path_j.size(); ++j) {
            if (path_i[i + j] != path_j[j]) {
                match = false;
                break;
            }
        }
        if (match) {
            overlap_length = path_i.size() - i;
            break;
        }
    }

    if (overlap_length > 0) {
        united_paths.insert(united_paths.end(), path_i.begin(), path_i.end() - overlap_length);
        united_paths.insert(united_paths.end(), path_j.begin(), path_j.end());
    }
    else {
        std::vector<int> shortest_path = bfs_shortest_path(path_i.back(), path_j.front(), graph);
        if (!shortest_path.empty()) {
            united_paths.insert(united_paths.end(), path_i.begin(), path_i.end());
            united_paths.insert(united_paths.end(), shortest_path.begin() + 1, shortest_path.end() - 1);
            united_paths.insert(united_paths.end(), path_j.begin(), path_j.end());
        }
    }

    return united_paths;
}

void Graph2::create_edges(const std::vector<std::vector<int>>& paths,
    const std::vector<std::vector<int>>& g1_adj) {
    for (int i = 0; i < number_of_vertices - 1; ++i) {
        for (int j = 0; j < number_of_vertices; ++j) {
            if (i != j && j != number_of_vertices - 2) {
                std::vector<int> path_ij = unite_paths(paths[i], paths[j], g1_adj);
                if (!path_ij.empty()) {
                    bool valid_edge = true;
                    for (int k = 0; k < number_of_vertices - 2; ++k) {
                        if (k != i && k != j && is_subpath(paths[k], path_ij)) {
                            valid_edge = false;
                            break;
                        }
                    }
                    if (valid_edge) {
                        add_edge(i, j);
                    }
                }
            }
        }
    }
}
