#include "TreeMap.hpp"
#include "AssocList.hpp"
#include "Vertex.hpp"
#include "Arc.hpp"
#include <iostream>
#include <iostream>
#include <stdexcept>

#include "DirectedGraph.hpp"   // твой граф
// include остальных твоих файлов подтянутся через DirectedGraph.hpp

// Пример содержимого дуги (вес не обязателен для топосорта)
// Но пусть будет, чтобы потом пригодилось для путей.
struct ArcData
{
    int weight;
    ArcData(int w = 1) : weight(w) {}
};

int main()
{
    try
    {
        std::cout << "=== CASE 1: DAG (no cycle) ===\n";

        graph::DirectedGraph<char, ArcData> g;

        // Вершины
        auto vA = g.add_vertex('A');
        auto vB = g.add_vertex('B');
        auto vC = g.add_vertex('C');
        auto vD = g.add_vertex('D');

        // Дуги (A->B, A->C, B->D, C->D)
        g.add_arc(ArcData(1), vA, vB);
        g.add_arc(ArcData(1), vA, vC);
        g.add_arc(ArcData(1), vB, vD);
        g.add_arc(ArcData(1), vC, vD);

        std::cout << "Graph:\n";
        g.Print();

        auto order = g.TopologicalSort();

        std::cout << "Topological order (VertexId): ";
        for (int i = 0; i < order.get_size(); i++)
        {
            std::cout << order.get(i) << " ";
        }
        std::cout << "\n";

        std::cout << "Topological order (contents): ";
        for (int i = 0; i < order.get_size(); i++)
        {
            auto id = order.get(i);
            std::cout << g.get_vertex(id).get_content() << " ";
        }
        std::cout << "\n\n";


        std::cout << "=== CASE 2: Graph with cycle ===\n";

        graph::DirectedGraph<int, ArcData> g2;

        auto v1 = g2.add_vertex(1);
        auto v2 = g2.add_vertex(2);
        auto v3 = g2.add_vertex(3);

        // Цикл: 1->2->3->1
        g2.add_arc(ArcData(1), v1, v2);
        g2.add_arc(ArcData(1), v2, v3);
        g2.add_arc(ArcData(1), v3, v1);

        std::cout << "Graph:\n";
        g2.Print();

        // Должно выбросить исключение
        auto order2 = g2.TopologicalSort();

        std::cout << "This line should not print. Size=" << order2.get_size() << "\n";
    }
    catch (const std::exception& e)
    {
        std::cout << "Exception caught: " << e.what() << "\n";
    }

    return 0;
}
