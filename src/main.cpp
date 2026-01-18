#include "IntegerInput.hpp"
#include <iostream>
#include <random>
#include <stdexcept>

#include "DirectedGraph.hpp"  

struct ArcData
{
    int weight;
    ArcData(int w = 1) : weight(w) {}
};

int main()
{
    try {
        graph::DirectedGraph<char, ArcData> g;

        bool running = true;
        while (running) {

            std::cout << "Menu:\n"
                      << "1.Random generate\n"
                      << "2.Show in console\n"
                      << "3.Show topologic sort\n"
                      << "0.Exit\n"
                    ;

            int opt = get_integer_input("Your choice:");
            switch (opt) {
                case 1: {
                    int v_count = get_integer_input("Enter vertices count: ");
                    double posib = get_double_input("Enter vertex chance: ");

                    std::random_device rd;
                    size_t seed = rd();

                    g.generate_random_dag(
                        v_count,      // n_vertices
                        posib,       // вероятность дуги
                        seed,       // seed
                        [](graph::VertexId i) -> int { return i; },
                        [](graph::VertexId from, graph::VertexId to) -> int { return from + to; }
                    );
                    break;
                }

                case 2: {
                    g.print(std::cout);
                    break;
                }

                case 3: {
                    auto order = g.topological_sort();
                    for (int i = 0; i < order.get_size(); i++) {
                        std::cout << order.get(i) << " ";
                    }
                    std::cout << std::endl;
                    break;
                }

                default:
                    running = false;
                    break;

                std::cout << std::endl;
            }

        }
    
    }
    catch (const std::exception& e)
    {
        std::cout << "Exception caught: " << e.what() << "\n";
    }

    return 0;
}
