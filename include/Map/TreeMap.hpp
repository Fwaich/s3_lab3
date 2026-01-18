#pragma once

#include <optional>
#include "BinaryTree.hpp"
#include "TreeMapIterator.hpp"
#include "IMap.hpp"
#include "Concepts.hpp"

template <typename TKey, typename TValue>
class TreeMap 
{
private:
    struct Key_Value {
        TKey key;
        std::optional<TValue> value;

        Key_Value(const TKey& k, TValue v) 
            : key(k), value(std::move(v)) {}

        Key_Value(const TKey& k) 
            : key(k), value(std::nullopt) {}

        bool operator<(const Key_Value& other) const {
            return key < other.key;
        }

        bool operator>(const Key_Value& other) const {
            return key > other.key;
        }

        bool operator==(const Key_Value& other) const {
            return key == other.key;
        }
    };

    BinaryTree<Key_Value> tree;
    size_t size;

public:
    TreeMap() = default;
    
    size_t get_size() const ;
    
    TreeMap<TKey, TValue>* add(const TKey& key, TValue value) ;
    TreeMap<TKey, TValue>* clear() ;
    
    TValue& get(const TKey& key) ;
    const TValue& get(const TKey& key) const ;
    
    TreeIterator<Key_Value> iterator() const {
        return tree.iterator();
    }

    bool update_value(const TKey& key, TValue) ;
    bool remove(const TKey& key) ;
    bool contains_key(const TKey& key) const ;

};

template <typename TKey, typename TValue>
TreeMap<TKey, TValue>*  TreeMap<TKey, TValue>::add(const TKey& key, TValue value) {
    Key_Value probe(key);
    
    if (tree.contains(probe)) 
        throw std::runtime_error("TreeMap: duplicate key");

    tree.add(Key_Value(key, value));
    size++;
    return this;
}

template <typename TKey, typename TValue>
TreeMap<TKey, TValue>*  TreeMap<TKey, TValue>::clear() {
    tree.clear();
    return this;
}

template <typename TKey, typename TValue>
size_t TreeMap<TKey, TValue>::get_size() const {
    return size;
}

template <typename TKey, typename TValue>
TValue& TreeMap<TKey, TValue>::get(const TKey& key) {
    Key_Value probe(key);
    Key_Value* found = tree.find_ptr(probe);

    if (!found || !found->value.has_value()) {
        throw std::runtime_error("No such key");
    }

    return *(found->value);
}

template <typename TKey, typename TValue>
const TValue& TreeMap<TKey, TValue>::get(const TKey& key) const{
    Key_Value probe(key);
    const Key_Value* found = tree.find_ptr(probe);

    if (!found || !found->value.has_value()) {
        throw std::runtime_error("No such key");
    }

    return *(found->value);
}


template <typename TKey, typename TValue>
bool TreeMap<TKey, TValue>::update_value(const TKey& key, TValue value) {
    Key_Value probe(key);
    Key_Value* found = tree.find_ptr(probe); // try_get надо

    if (found) {
        found->value = value;
        return true; 
    }
    return false;
}

template <typename TKey, typename TValue>
bool TreeMap<TKey, TValue>::contains_key(const TKey& key) const {
    return tree.contains(Key_Value(key));
}

template <typename TKey, typename TValue>
bool TreeMap<TKey, TValue>::remove(const TKey& key) {
    bool removed = tree.remove(Key_Value(key));
    if (removed) size--;
    return removed;
}