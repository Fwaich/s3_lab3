// #pragma once

// #include "TreeIterator.hpp"

// template <typename T>
// class Tree_Map_Iterator : public IMapIterator<T>
// {
// private:
//     TreeIterator<T> tree_it;

// public:
//     Tree_Map_Iterator(TreeIterator<T>&& it)
//         : tree_it(std::move(it)) 
//     {}

//     bool has_next() const override{
//         return tree_it.has_next();
//     }

//     T& next() override{
//         return tree_it.next();
//     }

// };