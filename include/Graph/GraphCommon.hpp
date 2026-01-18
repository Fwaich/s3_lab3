#pragma once

#include <cstdint>
#include <stdexcept>
#include <limits>

namespace graph
{
    using VertexId = std::uint32_t;  
    using ArcId    = std::uint32_t;  

    static constexpr VertexId InvalidVertexId = std::numeric_limits<VertexId>::max();
    static constexpr ArcId    InvalidArcId    = std::numeric_limits<ArcId>::max();

    
    class GraphError : public std::runtime_error
    {
    public:
        enum class Code
        {
            VertexNotFound,
            ArcNotFound,
            MultipleArcsNotAllowed,
            SelfLoopNotAllowed,
            InvalidOperation
        };

        GraphError(Code code, const char* message)
            : std::runtime_error(message), errorCode(code) {}

        Code code() const noexcept { return errorCode; }

    private:
        Code errorCode;
    };

    
    template <class K, class V>
    struct Pair
    {
        K key;
        V value;

        Pair() = default;
        Pair(const K& k, const V& v) : key(k), value(v) {}
    };

    enum class VertexColor : std::uint8_t
    {
        White = 0,  // не посещалась
        Gray  = 1,  // в процессе обхода
        Black = 2   // обработана
    };

}
