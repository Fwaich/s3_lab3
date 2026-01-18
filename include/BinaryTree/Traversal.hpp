#pragma once
#include <functional> 
#include "BinaryTree.hpp"
#include "Stack.hpp"
#include "TreeNode.hpp"

template <typename T>
class TreeTraversal {
public:
    virtual void reset(TreeNode<T>* root) = 0;
    virtual bool has_next() const = 0;
    virtual TreeNode<T>* next() = 0;
    virtual TreeNode<T>* peek() = 0;
    virtual TreeTraversal<T>* clone() = 0;
    virtual ~TreeTraversal() = default;
};

template <typename T>
class InOrderTraversal : public TreeTraversal<T> {
private:
    Stack<TreeNode<T>*> node_stack;
    TreeNode<T>* current;
    
    void push_left_nodes(TreeNode<T>* node) {
        while (node) {
            node_stack.push(node);
            node = node->left;
        }
    }
    
public:
    InOrderTraversal() = default;

    void reset(TreeNode<T>* root) override {
        while (!node_stack.empty()) {
            node_stack.pop();
        }
        current = root;
        push_left_nodes(root);
    }
    
    bool has_next() const override {
        return !node_stack.empty();
    }
    
    TreeNode<T>* next() override {
        if (!has_next()) {
            return nullptr;
        }
        
        TreeNode<T>* node = node_stack.get_top();
        node_stack.pop();
        
        if (node->right) {
            push_left_nodes(node->right);
        }
        
        return node;
    }

    TreeNode<T>* peek() override {
        return node_stack.get_top();
    }
    
    TreeTraversal<T>* clone() override {
        return new InOrderTraversal<T>();
    }
};

template <typename T>
class PreOrderTraversal : public TreeTraversal<T> {
private:
    Stack<TreeNode<T>*> node_stack;
    
public:
    PreOrderTraversal() = default;

    void reset(TreeNode<T>* root) override {
        while (!node_stack.empty()) {
            node_stack.pop();
        }
        
        if (root) {
            node_stack.push(root);
        }
    }
    
    bool has_next() const override {
        return !node_stack.empty();
    }
    
    TreeNode<T>* next() override {
        if (!has_next()) {
            return nullptr;
        }
        
        TreeNode<T>* node = node_stack.get_top();
        node_stack.pop();
        
        if (node->right) {
            node_stack.push(node->right);
        }
        if (node->left) {
            node_stack.push(node->left);
        }
        
        return node;
    }

    TreeNode<T>* peek() override {
        return node_stack.get_top();
    }
    
    TreeTraversal<T>* clone() override {
        return new PreOrderTraversal<T>();
    }
};