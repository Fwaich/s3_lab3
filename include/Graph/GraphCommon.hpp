#pragma once

// #include <cstdint>
#include <stdexcept>
#include <limits>

namespace graph
{
    using VertexId = size_t;  
    using ArcId = size_t;  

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
            : std::runtime_error(message), error_code(code) {}

        Code code() const noexcept { return error_code; }

    private:
        Code error_code;
    };

    
    template <class K, class V>
    struct Pair
    {
        K key;
        V value;

        Pair() = default;
        Pair(const K& k, const V& v) : key(k), value(v) {}
    };

    enum class VertexColor
    {
        White = 0,  // не посещалась
        Gray  = 1,  // в процессе обхода
        Black = 2   // обработана
    };

}
