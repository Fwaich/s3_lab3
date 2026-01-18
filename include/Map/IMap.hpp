#pragma once
#include "IMapIterator.hpp"

template <typename TKey, typename TValue>
class IMap 
{
public:
    virtual ~IMap() = default;

    virtual size_t get_size() const = 0;
    
    virtual IMap<TKey, TValue>* add(const TKey& key, TValue value) = 0;
    virtual IMap<TKey, TValue>* clear() = 0;
    
    virtual const TValue& get(const TKey& key) const = 0;
    virtual TValue& get(const TKey& key) = 0;
    
    // virtual IMapIterator<TValue> iterator() = 0;

    virtual bool update_value(const TKey& key, TValue) = 0;
    virtual bool remove(const TKey& key) = 0;
    virtual bool contains_key(const TKey& key) const = 0;
};