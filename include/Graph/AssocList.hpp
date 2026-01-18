#pragma once

#include "ArraySequence.hpp"
#include "GraphCommon.hpp"

namespace graph
{
    //обертка Tree_Map надо
    template <class K, class V>
    class AssocList
    {
    private:
        Array_Sequence<Pair<K, V>> items;

        int find_index(const K& key) const
        {
            int n = items.get_size();
            for (int i = 0; i < n; i++) 
            {
                if (items.get(i).key == key) 
                {
                    return i;
                }
            }
            return -1;
        }
        
    public:
        AssocList() : items() {}
        
        int size() const { return items.get_size(); }
        bool is_empty() const { return items.get_size() == 0; }
        
        bool contains_key(const K& key) const
        {
            return find_index(key) != -1;
        }
        
        V get(const K& key) const
        {
            int idx = find_index(key);
            
            if (idx == -1) throw std::runtime_error("AssocList: key not found");
            
            return items.get(idx).value;
        }
        
        void insert(const K& key, const V& value)
        {
            int idx = find_index(key);

            if (idx != -1) throw std::runtime_error("AssocList: duplicate key");
        
            items.append(Pair<K, V>(key, value));
        }
        
        void remove(const K& key)
        {
            int idx = find_index(key);

            if (idx != -1) items.RemoveAt(idx);
        }
        
        const Pair<K, V>& at(int index) const
        {
            return items.get(index);
        }
        
    };
    
}
    