#pragma once
#include <type_traits>
#include <stdexcept>
#include "LinkedList.hpp"
#include "Sequence.hpp"


template <typename T>
class List_Sequence: public Sequence<T>
{
private:
    Linked_List<T> items;
public:

    List_Sequence() = default;
    List_Sequence(T* arr, int count);
    List_Sequence(const Sequence<T>& seq);

    List_Sequence(const List_Sequence<T>& other);
    List_Sequence(List_Sequence<T>&& other) noexcept;

    ~List_Sequence() override = default;


    List_Sequence<T>* append(const T& item) override;
    List_Sequence<T>* prepend(const T& item) override;
    List_Sequence<T>* set(int index, const T& item) override;
    List_Sequence<T>* remove(int index) override;
    List_Sequence<T>* insert_at(int index, const Sequence<T>* other_seq) override ;

    T& get(int index) const override;
    T get_first() const override;
    T get_last() const override;
    int get_size() const override;
    List_Sequence<T>* get_subsequence(int start_index, int end_index) const override;

    List_Sequence<T>* map(std::function<T(T)> func) override;
    List_Sequence<T>* reset() override;

    List_Sequence<T>& operator=(const List_Sequence<T>& other);
    List_Sequence<T>& operator=(List_Sequence<T>&& other) noexcept;

};

template <typename T>
List_Sequence<T>::List_Sequence(T* arr, int count) : items(arr, count) {};

template <typename T>
List_Sequence<T>::List_Sequence(const Sequence<T>& seq){
    items = Linked_List<T>();

    for (int i = 0; i < seq.get_size(); i++){
        items.append(seq.get(i));
    }
}

template <typename T>
List_Sequence<T>::List_Sequence(const List_Sequence<T>& other) 
    : items(other.items) {
}

template <typename T>
List_Sequence<T>::List_Sequence(List_Sequence<T>&& other) noexcept 
    : items(std::move(other.items)) {
}

template <typename T>
List_Sequence<T>* List_Sequence<T>::append(const T& item){
    items.append(item);
    return this;
};

template <typename T>
List_Sequence<T>* List_Sequence<T>::prepend(const T& item){
    items.prepend(item);
    return this;
};

template <typename T>
List_Sequence<T>* List_Sequence<T>::set(int index, const T& item){
    items.set(index, item);
    return this;
};

template <typename T>
List_Sequence<T>* List_Sequence<T>::remove(int index){
    items.remove(index);
    return this;
};

template <typename T>
List_Sequence<T>* List_Sequence<T>::insert_at(int index, const Sequence<T>* other_seq){
    


    return this;
};

template <typename T>
T& List_Sequence<T>::get(int index) const{
    return items.get(index);
};

template <typename T>
T List_Sequence<T>::get_first() const {
    if (items.get_size() == 0)  throw std::out_of_range("Index out of range");
    return items.get_first();
};

template <typename T>
T List_Sequence<T>::get_last() const {
    if (items.get_size() == 0)  throw std::out_of_range("Index out of range");
    return items.get_last();
};

template <typename T>
int List_Sequence<T>::get_size() const{
    return items.get_size();
};

template <typename T>
List_Sequence<T>* List_Sequence<T>::get_subsequence(int start_index, int end_index) const {
    if (start_index < 0 || end_index >= items.get_size() || start_index > end_index) {
        throw std::out_of_range("Invalid subsequence range");
    }

    List_Sequence<T>* subsequence = new List_Sequence<T>();

    for (int i = start_index; i <= end_index; i++) {
        subsequence->append(this->get(i));
    }

    return subsequence;
}

template <typename T>
List_Sequence<T>* List_Sequence<T>::map(std::function<T(T)> func) {
    List_Sequence<T>* mapped_list = new List_Sequence<T>;

    for (int i = 0; i < items.get_size(); i++){
        T mapped_item = func(items.get(i));
        mapped_list->set(i, mapped_item);
    }

    return mapped_list;
}

template <typename T>
List_Sequence<T>* List_Sequence<T>::reset() {
    items.clear();

    return this;
}

template <typename T>
List_Sequence<T>& List_Sequence<T>::operator=(const List_Sequence<T>& other) {
    if (this != &other) {
        items = other.items;
    }
    return *this;
}

template <typename T>
List_Sequence<T>& List_Sequence<T>::operator=(List_Sequence<T>&& other) noexcept {
    if (this != &other) {
        items = std::move(other.items);
    }
    return *this;
}


// template <typename T>
// std::string List_Sequence<T>::to_string() const {
//     std::string result = "{";

//     for (int i = 0; i < items->get_size(); ++i) {
//         if constexpr (std::is_same_v<T, std::string>) {
//             result += items->get(i);
//         } else if constexpr (std::is_same_v<T, double>) {
//             std::ostringstream oss;
//             oss << std::fixed << std::setprecision(2) << items->get(i);
//             result += oss.str();
//         } else {
//             result += std::to_string(items->get(i));
//         }

//         if (i != items->get_size() - 1) {
//             result += ", ";
//         }
//     }

//     result += "}";
//     return result;
// }

