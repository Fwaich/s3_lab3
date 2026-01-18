#pragma once
#include <functional>
#include <stdexcept>
#include "TreeNode.hpp"
#include "Traversal.hpp"
#include "TreeIterator.hpp"

template<typename T>
class TreeTraversal;

template<typename T>
class InOrderTraversal;

template <typename T>
class BinaryTree {
public:
    using tnode = TreeNode<T>;

private:
    tnode* root;

public:
    BinaryTree() : root(nullptr) {}

    ~BinaryTree() {
        clear_r(root);
        root = nullptr;
    }

    void add(T value) {
        root = add_r(root, value);
    }

    T* find_ptr(const T& value) { // try_get надо(?)
        tnode* n = find_node_r(root, value);
        return n ? &n->data : nullptr;
    }

    const T* find_ptr(const T& value) const {
        tnode* n = find_node_r(root, value);
        return n ? &n->data : nullptr;
    }

    T get_min() const {
        if (!root) throw std::runtime_error("Tree is empty");
        return (find_min_node(root))->data;
    }

    T get_max() const {
        if (!root) throw std::runtime_error("Tree is empty");
        return (find_max_node(root))->data;
    }

    TreeIterator<T> iterator(TreeTraversal<T>* traversal = new InOrderTraversal<T>()) const {
        traversal->reset(root);
        return TreeIterator<T>(traversal);
    }

    bool remove(const T& value) {
        bool found = false;
        root = remove_r(root, value, found);
        return found;
    }

    bool contains(const T& value) const {
        return find_node_r(root, value) != nullptr;
    }

    BinaryTree<T>* extract_subtree(const T& value) {
        if (!root) throw std::runtime_error("root isn't init");

        tnode* target_node = find_node_r(root, value);
        if (!target_node) throw std::runtime_error("No such element");

        BinaryTree<T>* subtree = new BinaryTree<T>();
        subtree->root = clone_subtree_r(target_node);
        return subtree;
    }

    bool empty() const {
        return !root;
    }

    void clear() {
        clear_r(root);
        root = nullptr;
    }

private:
    int height_of(tnode* n) const {
        return n ? n->height : 0;
    }

    int balance_factor(tnode* n) const {
        return n ? (height_of(n->left) - height_of(n->right)) : 0;
    }

    void update_height(tnode* n) {
        if (!n) return;

        int max_h;
        if (height_of(n->left) >= height_of(n->right)) {
            max_h = height_of(n->left);
        } else {
            max_h = height_of(n->right);
        }

        n->height = 1 + max_h;
    }

    tnode* rotate_right(tnode* y) {
        tnode* x = y->left;
        tnode* T2 = x->right;

        x->right = y;
        y->left = T2;

        update_height(y);
        update_height(x);
        return x;
    }

    tnode* rotate_left(tnode* x) {
        tnode* y = x->right;
        tnode* T2 = y->left;

        y->left = x;
        x->right = T2;

        update_height(x);
        update_height(y);
        return y;
    }

    tnode* balance_node(tnode* n) {
        if (!n) return nullptr;

        update_height(n);
        int bf = balance_factor(n);

        if (bf > 1) {

            if (balance_factor(n->left) < 0) {
                n->left = rotate_left(n->left);
            }
            return rotate_right(n);
        }

        if (bf < -1) {

            if (balance_factor(n->right) > 0) {
                n->right = rotate_right(n->right);
            }
            return rotate_left(n);
        }

        return n;
    }

private:
    tnode* add_r(tnode* node, T value) {
        if (node == nullptr) return new tnode(value);

        if (value < node->data) {
            node->left = add_r(node->left, value);
        } else if (value > node->data) {
            node->right = add_r(node->right, value);
        } else {

            return node;
        }

        return balance_node(node);
    }

    void clear_r(tnode* node) {
        if (!node) return;
        clear_r(node->left);
        clear_r(node->right);
        delete node;
    }

    tnode* find_node_r(tnode* node, const T& value) const {
        if (!node) return nullptr;
        if (value == node->data) return node;
        if (value < node->data) return find_node_r(node->left, value);
        return find_node_r(node->right, value);
    }

    tnode* clone_subtree_r(tnode* node) {
        if (!node) return nullptr;
        tnode* new_node = new tnode(node->data);
        new_node->left = clone_subtree_r(node->left);
        new_node->right = clone_subtree_r(node->right);
        new_node->height = node->heigh;
        return new_node;
    }

    tnode* remove_r(tnode* node, const T& value, bool& found) {
        if (!node) return nullptr;

        if (value < node->data) {
            node->left = remove_r(node->left, value, found);
        } else if (value > node->data) {
            node->right = remove_r(node->right, value, found);
        } else {

            found = true;


            if (!node->left) {
                tnode* right = node->right;
                delete node;
                return right;
            }
            if (!node->right) {
                tnode* left = node->left;
                delete node;
                return left;
            }


            tnode* min_node = find_min_node(node->right);
            node->data = min_node->data;


            bool dummy_found = false;
            node->right = remove_r(node->right, min_node->data, dummy_found);
        }

        return balance_node(node);
    }

    tnode* find_min_node(tnode* node) const {
        while (node->left) node = node->left;
        return node;
    }

    tnode* find_max_node(tnode* node) const {
        while (node->right) node = node->right;
        return node;
    }
};
