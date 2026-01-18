#pragma once

#include "GraphCommon.hpp"

namespace graph
{
    template <class ArcContent>
    class Arc
    {
    private:
        ArcId arc_id;
        VertexId from_vertex;
        VertexId to_vertex;  
        ArcContent content; 

    public:

        Arc(ArcId id, VertexId from, VertexId to, const ArcContent& content)
            : arc_id(id), from_vertex(from), to_vertex(to), content(content) {}

        ArcId id() const noexcept { return arc_id; }
        VertexId from() const noexcept { return from_vertex; }
        VertexId to() const noexcept { return to_vertex; }

        const ArcContent& get_content() const noexcept { return content; }
        void set_content(const ArcContent& new_content) { content = new_content; }

    };
}
