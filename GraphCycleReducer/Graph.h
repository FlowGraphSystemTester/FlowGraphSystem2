#pragma once
#include <vector>

class Graph {
protected:
    int number_of_vertices;
    std::vector<std::vector<int>> adjacency_list;
    std::vector<char> vertex_types;

public:
    explicit Graph(int number_of_vertices);

    const std::vector<char>& get_vertex_types() const;
    void add_edge(int from, int to);
    const std::vector<std::vector<int>>& get_adjacency_list() const;
    int get_number_of_vertices() const;
    bool is_subpath(const std::vector<int>& first, const std::vector<int>& second) const;
};
