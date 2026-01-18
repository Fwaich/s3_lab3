#include <gtest/gtest.h>
#include "DirectedGraph.hpp"

TEST(GraphTest, GenerateRandomDAG) {
    graph::DirectedGraph<char, int> g;

    g.generate_random_dag(5, 0.5, 12345, 
        [](graph::VertexId i) -> char { return 'A' + i; }, 
        [](graph::VertexId from, graph::VertexId to) -> int { return from + to; });


    EXPECT_EQ(g.vertex_count(), 5);

    EXPECT_LE(g.arc_count(), 10);


    for (graph::VertexId from = 0; from < 5; ++from) {
        for (graph::VertexId to = from + 1; to < 5; ++to) {
        
            if (g.are_adjacent(from, to)) {
                EXPECT_GE(to, from);
            }
        }
    }
}

TEST(GraphTest, TopologicalSort) {
    graph::DirectedGraph<char, int> g;

    g.generate_random_dag(5, 0.5, 12345, 
        [](graph::VertexId i) -> char { return 'A' + i; }, 
        [](graph::VertexId from, graph::VertexId to) -> int { return from + to; });

    auto sorted = g.topological_sort();

    std::unordered_map<graph::VertexId, int> position_map;
    for (int i = 0; i < sorted.get_size(); ++i) {
        position_map[sorted.get(i)] = i;
    }

    for (graph::VertexId from = 0; from < 5; ++from) {
        for (graph::VertexId to = from + 1; to < 5; ++to) {
            if (g.are_adjacent(from, to)) {
                EXPECT_LT(position_map[from], position_map[to]);
            }
        }
    }
}

TEST(GraphTest, RandomArcGeneration) {
    graph::DirectedGraph<char, int> g;

    const double edge_probability = 0.5;
    const int v_count = 5;

    g.generate_random_dag(v_count, edge_probability, 12345, 
        [](graph::VertexId i) -> char { return 'A' + i; }, 
        [](graph::VertexId from, graph::VertexId to) -> int { return from + to; });

    int arc_count = g.arc_count();

    EXPECT_GE(arc_count, 0);
    EXPECT_LE(arc_count, 10);
}


