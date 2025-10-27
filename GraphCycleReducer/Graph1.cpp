#include "Graph1.h"
#include <algorithm>

Graph1::Graph1(int number_of_vertices) : Graph(number_of_vertices) {}

void Graph1::find_paths(int start, int current, std::vector<int>& path,
    std::vector<std::vector<int>>& paths, std::vector<bool>& visited) {
    path.push_back(current);

    if (adjacency_list[current].empty() ||
        std::all_of(adjacency_list[current].begin(), adjacency_list[current].end(),
            [&](int next) { return visited[next]; }) ||
        current == path.front()) {
        paths.push_back(path);
    }
    else {
        for (int next : adjacency_list[current]) {
            if (!visited[next]) {
                visited[next] = true;
                find_paths(start, next, path, paths, visited);
                visited[next] = false;
            }
        }
    }

    path.pop_back();
}

std::vector<std::vector<int>> Graph1::generate_paths() {
    std::vector<std::vector<int>> all_paths;

    for (int v = 0; v < number_of_vertices; ++v) {
        for (int neighbor : adjacency_list[v]) {
            std::vector<bool> visited(number_of_vertices, false);
            std::vector<int> path;
            path.push_back(v);
            visited[neighbor] = true;
            find_paths(v, neighbor, path, all_paths, visited);
        }
    }

    std::sort(all_paths.begin(), all_paths.end(),
        [](const std::vector<int>& a, const std::vector<int>& b) {
            return a.size() > b.size();
        });

    std::vector<std::vector<int>> filtered_paths;
    for (const auto& path : all_paths) {
        bool is_subpath_flag = false;
        for (const auto& filtered : filtered_paths) {
            if (is_subpath(path, filtered)) {
                is_subpath_flag = true;
                break;
            }
        }
        if (!is_subpath_flag) {
            filtered_paths.push_back(path);
        }
    }

    filtered_paths.push_back({ 0 });
    filtered_paths.push_back({ number_of_vertices - 1 });

    return filtered_paths;
}
