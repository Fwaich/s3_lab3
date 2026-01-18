#pragma once
#include <stdexcept>
#include <optional>
#include <functional>
#include "Sequences.hpp"
#include "IMap.hpp"
#include "SharedPtr.hpp"

template <typename TKey, typename TValue>
class Hash_Map : public IMap<TKey, TValue>
{
private:
    struct Key_Value {
        TKey key;
        TValue value;

        Key_Value(const TKey& k, const TValue& v) 
            : key(k), value(v) {}
    };

    Array_Sequence< List_Sequence<Key_Value> > buckets;
    std::function<size_t(const TKey&)> hash_function;
    size_t size;
    size_t capacity;

private:
    void rehash();
    
    std::optional<std::reference_wrapper<Key_Value>>
    get_bucket_and_find(const TKey& key);

    std::optional<std::reference_wrapper<const Key_Value>>
    get_bucket_and_find(const TKey& key) const;

public:
    Hash_Map(std::function<size_t(const TKey&)> hash_function, size_t capacity = 16);
    
    size_t get_size() const override;
    //set_capacity() сделать
    
    Hash_Map<TKey, TValue>* add(const TKey& key, const TValue& value) override;
    
    TValue get(const TKey& key) const override;
    
    bool contains_key(const TKey& key) const override;
    bool remove(const TKey& key) override;

};

template <typename TKey, typename TValue>
Hash_Map<TKey, TValue>::Hash_Map(std::function<size_t(const TKey&)> hash_function, size_t capacity)
    : hash_function(hash_function), size(0), 
    capacity(capacity), buckets(capacity) {
}

template <typename TKey, typename TValue>
std::optional<std::reference_wrapper<typename Hash_Map<TKey, TValue>::Key_Value>>
Hash_Map<TKey, TValue>::get_bucket_and_find(const TKey& key) {
    size_t index = hash_function(key) % capacity;
    auto& bucket = buckets.get(index);

    for (size_t i = 0; i < bucket.get_size(); i++) {
        auto& kv = bucket.get(i);
        if (kv.key == key) return kv;
    }

    return std::nullopt;
}

template <typename TKey, typename TValue>
std::optional<std::reference_wrapper<const typename Hash_Map<TKey, TValue>::Key_Value>>
Hash_Map<TKey, TValue>::get_bucket_and_find(const TKey& key) const {
    size_t index = hash_function(key) % capacity;
    const auto& bucket = buckets.get(index);

    for (size_t i = 0; i < bucket.get_size(); i++) {
        const auto& kv = bucket.get(i);
        if (kv.key == key) return kv;
    }

    return std::nullopt;
}


template <typename TKey, typename TValue>
void Hash_Map<TKey, TValue>::rehash() {
    if (size < capacity * 2) return; //при remove уменьшать

    auto old_buckets = std::move(buckets);
    capacity *= 2;
    buckets = Array_Sequence<List_Sequence<Key_Value>>(capacity);

    size = 0;
    for (size_t i = 0; i < old_buckets.get_size(); i++) {
        auto& bucket = old_buckets.get(i);
        for (size_t j = 0; j < bucket.get_size(); j++) {
            auto& kv = bucket.get(j);
            this->add(kv.key, kv.value);
        }        
    }
}

template <typename TKey, typename TValue>
size_t Hash_Map<TKey, TValue>::get_size() const {
    return size;
}

template <typename TKey, typename TValue>
Hash_Map<TKey, TValue>* Hash_Map<TKey, TValue>::add(const TKey& key, const TValue& value) {
    if (auto kv = get_bucket_and_find(key)) {
        kv->get().value = value;
        return this;
    }

    size_t index = hash_function(key) % capacity;
    buckets.get(index).append(Key_Value(key, value));
    size++;
    rehash();

    return this;
}

template <typename TKey, typename TValue>
TValue Hash_Map<TKey, TValue>::get(const TKey& key) const {
    if (auto kv = get_bucket_and_find(key)) {
        return kv->get().value;
    }
    throw std::runtime_error("Key not found");
}

template <typename TKey, typename TValue>
bool Hash_Map<TKey, TValue>::contains_key(const TKey& key) const {
    return get_bucket_and_find(key).has_value();
}

template <typename TKey, typename TValue>
bool Hash_Map<TKey, TValue>::remove(const TKey& key) {
    size_t index = hash_function(key) % capacity;

    auto& bucket = buckets.get(index);

    for (size_t i = 0; i < bucket.get_size(); i++){
        Key_Value& kv = bucket.get(i);
        if (kv.key == key) {
            bucket.remove(i); 
            size--;
            return true;
        }
    }
    
    return false;
}

