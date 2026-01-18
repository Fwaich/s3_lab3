#pragma once

#include "GraphCommon.hpp"
#include "AssocList.hpp"

namespace graph
{
    template <class VertexContent>
    class Vertex
    {
    private:
        VertexId vertex_id;
        VertexContent content;

        AssocList<VertexId, ArcId> outgoing;
        AssocList<VertexId, ArcId> incoming;

    public:

        Vertex(VertexId id, const VertexContent& content)
            : vertex_id(id), content(content) {}

        VertexId id() const noexcept { return vertex_id; }

        const VertexContent& get_content() const noexcept { return content; }
        void set_content(const VertexContent& newContent) { content = newContent; }

        const AssocList<VertexId, ArcId>& get_outgoing() const noexcept { return outgoing; }
        const AssocList<VertexId, ArcId>& get_incoming() const noexcept { return incoming; }

        void add_outgoing(VertexId neighbor_id, ArcId arc_id)
        {
            outgoing.insert(neighbor_id, arc_id);
        }

        void add_incoming(VertexId neighbor_id, ArcId arc_id)
        {
            incoming.insert(neighbor_id, arc_id);
        }

        void remove_outgoing(VertexId neighbor_id)
        {
            outgoing.remove(neighbor_id);
        }

        void remove_incoming(VertexId neighbor_id)
        {
            incoming.remove(neighbor_id);
        }
    
    };
}
