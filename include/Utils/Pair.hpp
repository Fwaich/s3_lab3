#pragma once

template <typename T, typename V>
struct Pair
{
    T first;
    V second;

    Pair() = default;

    Pair(const T& f, const V& s)
        : first(f), second(s) {}
};
