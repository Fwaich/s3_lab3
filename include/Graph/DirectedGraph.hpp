#pragma once

#include <iostream>
#include "GraphCommon.hpp"
#include "ArraySequence.hpp"
#include "Stack.hpp"
#include "Vertex.hpp"
#include "Arc.hpp"
#include "TreeMap.hpp"

namespace graph
{
    template <class VertexContent, class ArcContent>
    class DirectedGraph
    {
    private:
        Tree_Map<VertexId, Vertex<VertexContent>> vertices;
        Tree_Map<ArcId, Arc<ArcContent>> arcs;

        VertexId last_vertex;
        ArcId last_arc;

    public:
        DirectedGraph() : vertices(), arcs(), last_vertex(0), last_arc(0) {}

        VertexId add_vertex(const VertexContent& content)
        {
            VertexId id = last_vertex;
            last_vertex++;

            Vertex<VertexContent> v(id, content);
            vertices.add(id, v);
            return id;
        }

        void remove_vertex(const VertexId& id)
        {
            if (!vertices.contains_key(id)) return;

            // ВАЖНО: нельзя итерироваться по incoming/outgoing напрямую,
            // одновременно модифицируя их (remove_arc будет менять структуры).
            // Поэтому сначала собираем списки соседей в отдельные последовательности.

            Array_Sequence<VertexId> incoming_from;
            Array_Sequence<VertexId> outgoing_to;

            {
                const Vertex<VertexContent>& v = vertices.get(id);

                int in_count = v.get_incoming().size();
                for (int i = 0; i < in_count; i++)
                {
                    incoming_from.append(v.get_incoming().at(i).key);
                }

                int out_count = v.get_outgoing().size();
                for (int i = 0; i < out_count; i++)
                {
                    outgoing_to.append(v.get_outgoing().at(i).key);
                }
            }

            // Сначала удаляем все входящие дуги: (from -> id)
            int in_N = incoming_from.get_size();
            for (int i = 0; i < in_N; i++)
            {
                remove_arc(incoming_from.get(i), id);
            }

            // Потом удаляем все исходящие дуги: (id -> to)
            int out_N = outgoing_to.get_size();
            for (int i = 0; i < out_N; i++)
            {
                remove_arc(id, outgoing_to.get(i));
            }

            vertices.remove(id);
        }

        ArcId add_arc(const ArcContent& content, const VertexId& from, const VertexId& to)
        {
            if (!vertices.contains_key(from) || !vertices.contains_key(to))
            {
                throw GraphError(GraphError::Code::VertexNotFound, "add_arc: vertex not found");
            }

            if (are_adjacent(from, to))
            {
                throw GraphError(GraphError::Code::MultipleArcsNotAllowed, "add_arc: multiple arcs are not allowed");
            }

            ArcId id = last_arc;
            last_arc++;

            Arc<ArcContent> a(id, from, to, content);
            arcs.add(id, a);

            Vertex<VertexContent>& v_from = vertices.get(from);
            Vertex<VertexContent>& v_to   = vertices.get(to);

            v_from.add_outgoing(to, id);
            v_to.add_incoming(from, id);

            return id;
        }

        void remove_arc(const VertexId& from, const VertexId& to)
        {
            if (!vertices.contains_key(from) || !vertices.contains_key(to)) return;

            Vertex<VertexContent>& v_from = vertices.get(from);

            if (!v_from.get_outgoing().contains_key(to)) return;

            ArcId arc_id = v_from.get_outgoing().get(to);

            if (arcs.contains_key(arc_id))
            {
                arcs.remove(arc_id);
            }

            Vertex<VertexContent>& v_to = vertices.get(to);

            v_from.remove_outgoing(to);
            v_to.remove_incoming(from);
        }

        bool are_adjacent(const VertexId& from, const VertexId& to) const
        {
            if (!vertices.contains_key(from))
            {
                throw GraphError(GraphError::Code::VertexNotFound, "are_adjacent: vertex not found");
            }

            const Vertex<VertexContent>& v_from = vertices.get(from);
            return v_from.get_outgoing().contains_key(to);
        }

        Vertex<VertexContent>& get_vertex(const VertexId& id)
        {
            if (!vertices.contains_key(id))
            {
                throw GraphError(GraphError::Code::VertexNotFound, "get_vertex: vertex not found");
            }
            return vertices.get(id);
        }

        const Vertex<VertexContent>& get_vertex(const VertexId& id) const
        {
            if (!vertices.contains_key(id))
            {
                throw GraphError(GraphError::Code::VertexNotFound, "get_vertex: vertex not found");
            }
            return vertices.get(id);
        }

        Arc<ArcContent>& get_arc(const ArcId& id)
        {
            if (!arcs.contains_key(id))
            {
                throw GraphError(GraphError::Code::ArcNotFound, "get_arc: arc not found");
            }
            return arcs.get(id);
        }

        const Arc<ArcContent>& get_arc(const ArcId& id) const
        {
            if (!arcs.contains_key(id))
            {
                throw GraphError(GraphError::Code::ArcNotFound, "get_arc: arc not found");
            }
            return arcs.get(id);
        }

    public:

        template <class Client>
        void DFS(const VertexId& start, Client& client)
        {
            if (!vertices.contains_key(start))
            {
                throw GraphError(GraphError::Code::VertexNotFound, "DFS: start vertex not found");
            }
        
            Tree_Map<VertexId, bool> visited;
        
            auto is_visited = [&](VertexId v) -> bool
            {
                if (!visited.contains_key(v)) return false;
                return visited.get(v);
            };
        
            auto mark_visited = [&](VertexId v)
            {
                if (visited.contains_key(v))
                {
                    visited.get(v) = true;
                }
                else
                {
                    visited.add(v, true);
                }
            };
        
            Stack<VertexId> stack;
            stack.push(start);
        
            while (!stack.empty())
            {
                VertexId current = stack.get_top();
                stack.pop();
            
                if (is_visited(current)) continue;
            
                mark_visited(current);
            
                Vertex<VertexContent>& v_current = vertices.get(current);
                client.examine_vertex(current, v_current.get_content());
            
                const AssocList<VertexId, ArcId>& outgoing = v_current.get_outgoing();
                int deg = outgoing.size(); //степень вершины
            
                for (int i = deg - 1; i >= 0; i--)
                {
                    VertexId next = outgoing.at(i).key;
                    ArcId arc_id = outgoing.at(i).value;
                
                    Arc<ArcContent>& arc = arcs.get(arc_id);
                    client.examine_arc(arc_id, arc.get_content(), arc.from(), arc.to());
                
                    if (!is_visited(next))
                    {
                        stack.push(next);
                    }
                }
            }
        }

        Array_Sequence<VertexId> TopologicalSort() const
        {
            Tree_Map<VertexId, VertexColor> color;
        
            auto get_color = [&](VertexId v) -> VertexColor
            {
                if (!color.contains_key(v)) return VertexColor::White;
                return color.get(v);
            };
        
            auto set_color = [&](VertexId v, VertexColor c)
            {
                if (color.contains_key(v))
                {
                    color.get(v) = c;
                }
                else
                {
                    color.add(v, c);
                }
            };
        
            // Стек "выхода" (finish stack)
            Stack<VertexId> finish;
        
            // Кадр итеративного DFS для корректного "момента выхода"
            struct Frame
            {
                VertexId v;
                int next_index;
            };
        
            Stack<Frame> dfs;
        
            // Запускаем DFS из каждой вершины (граф может быть несвязным)
            auto it = vertices.iterator(); // InOrder, порядок не важен
            while (it.has_next())
            {
                auto& kv = it.next();
                VertexId start = kv.key;
            
                if (get_color(start) != VertexColor::White) continue;
            
                dfs.push(Frame{start, 0});
                set_color(start, VertexColor::Gray);
            
                while (!dfs.empty())
                {
                    Frame& fr = dfs.get_top();
                    VertexId current = fr.v;
                
                    const Vertex<VertexContent>& v_current = vertices.get(current);
                    const AssocList<VertexId, ArcId>& outgoing = v_current.get_outgoing();
                
                    bool went_deeper = false;
                
                    while (fr.next_index < outgoing.size())
                    {
                        VertexId next = outgoing.at(fr.next_index).key;
                        fr.next_index++;
                    
                        VertexColor c = get_color(next);
                    
                        if (c == VertexColor::Gray)
                        {
                            throw GraphError(GraphError::Code::InvalidOperation,
                                             "TopologicalSort: graph has a cycle");
                        }
                    
                        if (c == VertexColor::White)
                        {
                            dfs.push(Frame{next, 0});
                            set_color(next, VertexColor::Gray);
                            went_deeper = true;
                            break;
                        }
                    
                    }
                
                    if (went_deeper) continue;
                
                    // Все соседи обработаны => "выходим" из вершины
                    set_color(current, VertexColor::Black);
                    finish.push(current);
                    dfs.pop();
                }
            }
        
            // Снимаем вершины со finish: получаем топологический порядок
            Array_Sequence<VertexId> order;
            while (!finish.empty())
            {
                order.append(finish.get_top());
                finish.pop();
            }
        
            return order;
        }


        void Print() const //временная пакость
        {
            std::cout << "Vertices:\n";
            auto vit = vertices.iterator();
            while (vit.has_next())
            {
                auto& kv = vit.next();
                VertexId v = kv.key;
            
                std::cout << "  V=" << v << " outgoing: ";
            
                const Vertex<VertexContent>& vx = vertices.get(v);
                const AssocList<VertexId, ArcId>& out = vx.get_outgoing();
            
                for (int i = 0; i < out.size(); i++)
                {
                    VertexId to = out.at(i).key;
                    ArcId a = out.at(i).value;
                    std::cout << "(" << v << "->" << to << ", arc=" << a << ") ";
                }
            
                std::cout << "\n";
            }
        }


    };
}
