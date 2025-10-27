#include "Graph.h"

Graph::Graph(int number_of_vertices)
    : number_of_vertices(number_of_vertices), adjacency_list(number_of_vertices), vertex_types() {
}

const std::vector<char>& Graph::get_vertex_types() const {
    return vertex_types;
}

void Graph::add_edge(int from, int to) {
    adjacency_list[from].push_back(to);
}

const std::vector<std::vector<int>>& Graph::get_adjacency_list() const {
    return adjacency_list;
}

int Graph::get_number_of_vertices() const {
    return number_of_vertices;
}

bool Graph::is_subpath(const std::vector<int>& first, const std::vector<int>& second) const {
    if (first.empty() || second.empty()) return false;
    if (first.size() > second.size()) return false;

    for (size_t i = 0; i <= second.size() - first.size(); ++i) {
        bool match = true;
        for (size_t j = 0; j < first.size(); ++j) {
            if (second[i + j] != first[j]) {
                match = false;
                break;
            }
        }
        if (match) {
            return true;
        }
    }

    return false;
}
