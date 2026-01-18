#pragma once
#include "Traversal.hpp"
#include "IMapIterator.hpp"
#include "ArraySequence.hpp"
#include "TreeNode.hpp"
#include "Stack.hpp"

template<typename T>
class TreeTraversal;

template <typename T>
class TreeIterator
{
private:
    TreeTraversal<T>* traversal;

public:
    TreeIterator(TreeTraversal<T>* t)
        : traversal(t) 
    {}

    ~TreeIterator() {
        delete traversal;
    }

    bool has_next() const {
        return traversal->has_next();
    }

    T& next() {
        if (this->has_next()) return traversal->next()->data;

        throw std::runtime_error("No more elements");
    }

    T& peek() {
        return (traversal->peek())->data;
    }

};
