#pragma once

// #include <iostream> //временная пакость
#include <random>
#include <cstdint>
#include <stdexcept>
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
        TreeMap<VertexId, Vertex<VertexContent>> vertices;
        TreeMap<ArcId, Arc<ArcContent>> arcs;

        VertexId last_vertex;
        ArcId last_arc;

    public:
        DirectedGraph() : vertices(), arcs(), last_vertex(0), last_arc(0) {}

        VertexId add_vertex(const VertexContent& content) {
            VertexId id = last_vertex;
            last_vertex++;

            Vertex<VertexContent> v(id, content);
            vertices.add(id, v);
            return id;
        }

        void remove_vertex(const VertexId& id) {
            if (!vertices.contains_key(id)) return;

            ArraySequence<VertexId> incoming_from; //потому что remove_arc меняет
            ArraySequence<VertexId> outgoing_to;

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

            int in_N = incoming_from.get_size();
            for (int i = 0; i < in_N; i++)
            {
                remove_arc(incoming_from.get(i), id);
            }

            int out_N = outgoing_to.get_size();
            for (int i = 0; i < out_N; i++)
            {
                remove_arc(id, outgoing_to.get(i));
            }

            vertices.remove(id);
        }

        ArcId add_arc(const ArcContent& content, const VertexId& from, const VertexId& to) {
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

        void remove_arc(const VertexId& from, const VertexId& to) {
            if (!vertices.contains_key(from) || !vertices.contains_key(to)) return;

            Vertex<VertexContent>& v_from = vertices.get(from);

            if (!v_from.get_outgoing().contains_key(to)) return;

            ArcId arc_id = v_from.get_outgoing().get(to);

            if (arcs.contains_key(arc_id)) {
                arcs.remove(arc_id);
            }

            Vertex<VertexContent>& v_to = vertices.get(to);

            v_from.remove_outgoing(to);
            v_to.remove_incoming(from);
        }

        bool are_adjacent(const VertexId& from, const VertexId& to) const {
            if (!vertices.contains_key(from)) {
                throw GraphError(GraphError::Code::VertexNotFound, "are_adjacent: vertex not found");
            }

            const Vertex<VertexContent>& v_from = vertices.get(from);
            return v_from.get_outgoing().contains_key(to);
        }

        Vertex<VertexContent>& get_vertex(const VertexId& id) {
            if (!vertices.contains_key(id)) {
                throw GraphError(GraphError::Code::VertexNotFound, "get_vertex: vertex not found");
            }
            return vertices.get(id);
        }

        const Vertex<VertexContent>& get_vertex(const VertexId& id) const{
            if (!vertices.contains_key(id)) {
                throw GraphError(GraphError::Code::VertexNotFound, "get_vertex: vertex not found");
            }
            return vertices.get(id);
        }

        Arc<ArcContent>& get_arc(const ArcId& id)
        {
            if (!arcs.contains_key(id)) {
                throw GraphError(GraphError::Code::ArcNotFound, "get_arc: arc not found");
            }
            return arcs.get(id);
        }

        const Arc<ArcContent>& get_arc(const ArcId& id) const {
            if (!arcs.contains_key(id)) {
                throw GraphError(GraphError::Code::ArcNotFound, "get_arc: arc not found");
            }
            return arcs.get(id);
        }

    public:

        template <class Client>
        void DFS(const VertexId& start, Client& client) {
            if (!vertices.contains_key(start)) {
                throw GraphError(GraphError::Code::VertexNotFound, "DFS: start vertex not found");
            }
        
            TreeMap<VertexId, bool> visited;
        
            auto is_visited = [&](VertexId v) -> bool {
                if (!visited.contains_key(v)) return false;
                return visited.get(v);
            };
        
            auto mark_visited = [&](VertexId v) {
                if (visited.contains_key(v)) {
                    visited.get(v) = true;
                } else {
                    visited.add(v, true);
                }
            };
        
            Stack<VertexId> stack;
            stack.push(start);
        
            while (!stack.empty()) {
                VertexId current = stack.get_top();
                stack.pop();
            
                if (is_visited(current)) continue;
            
                mark_visited(current);
            
                Vertex<VertexContent>& v_current = vertices.get(current);
                client.examine_vertex(current, v_current.get_content());
            
                const AssocList<VertexId, ArcId>& outgoing = v_current.get_outgoing();
                int deg = outgoing.size(); //степень вершины
            
                for (int i = deg - 1; i >= 0; i--) {
                    VertexId next = outgoing.at(i).key;
                    ArcId arc_id = outgoing.at(i).value;
                
                    Arc<ArcContent>& arc = arcs.get(arc_id);
                    client.examine_arc(arc_id, arc.get_content(), arc.from(), arc.to());
                
                    if (!is_visited(next)) {
                        stack.push(next);
                    }
                }
            }
        }

        ArraySequence<VertexId> topological_sort() const {
            TreeMap<VertexId, VertexColor> color;
        
            auto get_color = [&color](const VertexId& v) -> VertexColor {
                if (!color.contains_key(v)) return VertexColor::White;
                return color.get(v);
            };
        
            auto set_color = [&color](const VertexId& v, const VertexColor& c) {
                if (color.contains_key(v)) {
                    color.get(v) = c;
                } else {
                    color.add(v, c);
                }
            };
        
            Stack<VertexId> finish;
        
            struct Frame
            {
                VertexId v;
                int next_index;
            };
        
            Stack<Frame> dfs;
        
            auto it = vertices.iterator();
            while (it.has_next()) {
                auto& kv = it.next();
                VertexId start = kv.key;
            
                if (get_color(start) != VertexColor::White) continue;
            
                dfs.push(Frame{start, 0});
                set_color(start, VertexColor::Gray);
            
                while (!dfs.empty()) {
                    Frame& fr = dfs.get_top();
                    VertexId current = fr.v;
                
                    const Vertex<VertexContent>& v_current = vertices.get(current);
                    const AssocList<VertexId, ArcId>& outgoing = v_current.get_outgoing();
                
                    bool went_deeper = false;
                
                    while (fr.next_index < outgoing.size()) {
                        VertexId next = outgoing.at(fr.next_index).key;
                        fr.next_index++;
                    
                        VertexColor c = get_color(next);
                    
                        if (c == VertexColor::Gray) {
                            throw GraphError(GraphError::Code::InvalidOperation,
                                             "topological_sort: graph has a cycle");
                        }
                    
                        if (c == VertexColor::White) {
                            dfs.push(Frame{next, 0});
                            set_color(next, VertexColor::Gray);
                            went_deeper = true;
                            break;
                        }
                    
                    }
                
                    if (went_deeper) continue;
                
                    set_color(current, VertexColor::Black);
                    finish.push(current);
                    dfs.pop();
                }
            }
        
            ArraySequence<VertexId> order;
            while (!finish.empty()) {
                order.append(finish.get_top());
                finish.pop();
            }
        
            return order;
        }

        template <class VertexFactory, class ArcFactory>
        void generate_random_dag(std::uint32_t n_vertices,
                                 double edge_probability,
                                 std::uint32_t seed,
                                 VertexFactory make_vertex_content,
                                 ArcFactory make_arc_content)
        {
            if (edge_probability < 0.0 || edge_probability > 1.0)
            {
                throw std::runtime_error("generate_random_dag: edge_probability must be in [0,1]");
            }

            clear();

            std::mt19937 rng(seed);
            std::uniform_real_distribution<double> prob(0.0, 1.0);

            ArraySequence<VertexId> ids;
            for (size_t i = 0; i < n_vertices; i++)
            {
                VertexContent vc = make_vertex_content(static_cast<VertexId>(i));
                VertexId id = add_vertex(vc);
                ids.append(id);
            }

            for (size_t i = 0; i < n_vertices; i++)
            {
                for (size_t j = i + 1; j < n_vertices; j++)
                {
                    if (prob(rng) <= edge_probability)
                    {
                        VertexId from = ids.get(i);
                        VertexId to   = ids.get(j);

                        ArcContent ac = make_arc_content(from, to);
                        add_arc(ac, from, to);
                    }
                }
            }
        }



        void print(std::ostream& out) const {

            out << "Vertices: " << vertex_count() << "\n";
            out << "Arcs: " << arc_count() << "\n";

            auto vit = vertices.iterator();
            while (vit.has_next()) {
                auto& kv = vit.next();
                VertexId v_id = kv.key;

                out << "V " << v_id << ": ";

                const Vertex<VertexContent>& v = vertices.get(v_id);
                const AssocList<VertexId, ArcId>& out_list = v.get_outgoing();

                if (out_list.size() == 0) {
                    out << "(no outgoing)";
                } else {
                    for (int i = 0; i < out_list.size(); i++)
                    {
                        VertexId to = out_list.at(i).key;
                        ArcId a = out_list.at(i).value;
                        out << "-> " << to << "(a=" << a << ") ";
                    }
                }
            
                out << "\n";
            }
        }

        public:
            void clear() {
                vertices.clear();
                arcs.clear();
                last_vertex = 0;
                last_arc = 0;
            }

            size_t vertex_count() const {
                return vertices.get_size();
            }
        
            size_t arc_count() const {
                return arcs.get_size();
            }



    };
}
