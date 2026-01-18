#pragma once

#include <stdexcept>

template <typename T>
class Linked_List
{
private:
    struct  Node
    {
        T value;
        Node* next;
        Node* prev;
        Node(T new_value, Node* new_next = nullptr, Node* new_prev = nullptr):
        value(new_value), next(new_next), prev(new_prev) {};
    };

    Node* head;
    Node* tail;
    size_t length;
    
public:
    Linked_List();
    Linked_List(T* arr, int count);

    Linked_List (const Linked_List<T>& other);
    Linked_List(Linked_List<T>&& other) noexcept;

    ~Linked_List();

    void append(const T& item);
    void prepend(const T& item);
    void set(int index, const T& item);
    void remove(int index); 
    void remove_first();                    
    void remove_last(); 
    void clear();

    T& get(int index) const;
    T get_first() const;
    T get_last()const;

    int get_size() const;


    Linked_List<T>& operator=(const Linked_List<T>& other);
    Linked_List<T>& operator=(Linked_List<T>&& other) noexcept;
};


template <typename T>
Linked_List<T>::Linked_List(): head(nullptr), tail(nullptr), length(0){}

template <typename T>
Linked_List<T>::Linked_List(T* arr, int count){
    length = 0;
    for (int i = 0; i < count; i++){
        append(arr[i]);
    }
};

template <typename T>
Linked_List<T>::Linked_List(const Linked_List<T>& other) {
    head = tail = nullptr;
    length = 0;
    
    Node* current = other.head;
    while (current) {
        append(current->value);
        current = current->next;
    }
}

template <typename T>
Linked_List<T>::Linked_List(Linked_List<T>&& other) noexcept
    : head(other.head), tail(other.tail), length(other.length) {

    other.head = nullptr;
    other.tail = nullptr;
    other.length = 0;
}

template <typename T>
Linked_List<T>::~Linked_List(){
    clear();
};

template <typename T>
void Linked_List<T>::append(const T& item){
    Node* node = new Node(item);

    if (length == 0) {
        head = node;
        tail = node;
        length++;
        return; 
    }

    tail->next = node;
    node->prev = tail;
    tail = node;
    length++;
};

template <typename T>
void Linked_List<T>::prepend(const T& item){
    if (length == 0){
        append(item);
        return;
    }

    Node* node = new Node(item);
    node->next = head;
    head->prev = node;
    head = node;
    length++;
}

template <typename T>
void Linked_List<T>::set(int index, const T& item){
    if (index < 0 || index >= length) throw std::out_of_range("Index out of range");

    Node* node = head;
    for (int i = 0; i < index; i++) {
        node = node->next;
    }

    node->value = item;
}

template <typename T>
void Linked_List<T>::remove_first() {
    if (length == 0) throw std::out_of_range("List is empty");
    
    if (length == 1) {
        delete head;
        head = tail = nullptr;
    } else {
        Node* new_head = head->next;
        delete head;
        head = new_head;
        head->prev = nullptr;
    }
    length--;
}

template <typename T>
void Linked_List<T>::remove_last() {
    if (length == 0) throw std::out_of_range("List is empty");
    
    if (length == 1) {
        delete tail;
        head = tail = nullptr;
    } else {
        Node* new_tail = tail->prev;
        delete tail;
        tail = new_tail;
        tail->next = nullptr;
    }
    length--;
}


template <typename T>
void Linked_List<T>::clear() {
    while (head) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
    tail = nullptr;
    length = 0;
}


template <typename T>
void Linked_List<T>::remove(int index) {
    if (index < 0 || index >= length) throw std::out_of_range("Index out of range");
    
    if (index == 0) {
        remove_first();
        return;
    }
    
    if (index == length - 1) {
        remove_last();
        return;
    }
    
    Node* node_to_remove = head;
    for (int i = 0; i < index; i++) {
        node_to_remove = node_to_remove->next;
    }
    
    node_to_remove->prev->next = node_to_remove->next;
    node_to_remove->next->prev = node_to_remove->prev;
    
    delete node_to_remove;
    length--;
}


template <typename T>
T& Linked_List<T>::get(int index) const{
    if (index >= length || index < 0) throw std::out_of_range("Index out of range");

    Node* node = head;
    for (int i = 0; i < index; i++) {
        node = node->next;
    }

    return node->value;
}

template <typename T>
T Linked_List<T>::get_first() const {
    return head->value;
}

template <typename T>
T Linked_List<T>::get_last() const {
    return tail->value;
};

template <typename T>
int Linked_List<T>::get_size() const {
    return length;
}

template <typename T>
Linked_List<T>& Linked_List<T>::operator=(const Linked_List<T>& other) {
    if (this != &other) { 
        clear();
        
        Node* current = other.head;
        while (current) {
            append(current->value);
            current = current->next;
        }
    }
    return *this;
}

template <typename T>
Linked_List<T>& Linked_List<T>::operator=(Linked_List<T>&& other) noexcept {
    if (this != &other) {
        clear();
        
        head = other.head;
        tail = other.tail;
        length = other.length;
        
    
        other.head = nullptr;
        other.tail = nullptr;
        other.length = 0;
    }
    return *this;
}