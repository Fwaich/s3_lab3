#pragma once

#include <stdexcept>

template <typename T>
class Stack 
{
private:
    struct Node {
        T data;
        Node* prev;   
    };

    Node* top;

public:

    Stack() : top(nullptr) {}

    ~Stack() {
        while (!empty()) {
            pop();
        }
    }

    Stack* push(const T& data) {
        if (!top) {
            top = new Node{data, nullptr};
            return this;
        }

        Node* new_node = new Node{data, top};
        top = new_node;

        return this;
    }

    Stack* pop() {
        if (this->empty()) throw std::runtime_error("No elements in stack");

        Node* temp = top;
        top = top->prev;
        delete temp;

        return this;
    }

    T& get_top() {
        if (this->empty()) throw std::runtime_error("No elements in stack");

        return top->data;
    }

    bool empty() const {
        return top == nullptr;
    }
 
};