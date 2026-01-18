#pragma once

#include <concepts>

template<typename V>
concept Comparable = requires(V a, V b) {
    {a == b} -> std::convertible_to<bool>;
    {a != b} -> std::convertible_to<bool>;
    {a < b} -> std::convertible_to<bool>;
    {a > b} -> std::convertible_to<bool>;
    // {a <= b} -> std::convertible_to<bool>;
    // {a >= b} -> std::convertible_to<bool>;
};

template<typename V>
concept  AddSub = requires(V a, V b) {
    {a + b} -> std::convertible_to<V>;
    {a - b} -> std::convertible_to<V>;
};