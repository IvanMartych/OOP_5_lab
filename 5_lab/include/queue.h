#pragma once

#include <memory_resource>
#include <stdexcept>
#include <memory>


template <typename T>
class Queue 
{
    private:
        // структура узла очереди
        struct Node 
        {
            T data; // данные узла
            Node* next; // ссылка на следующий элемент
            
            template<typename... Args>
            Node(Args&&... args): data(std::forward<Args>(args)...), next(nullptr){}
        };
        
        Node* head; // указатель на голову очереди (первый элемент)
        Node* tail; // указатель на хвост очереди (последний элемент)
        size_t size_; // размер очереди
        std::pmr::polymorphic_allocator<Node> allocator; // аллокатор

    public:
        // класс итератора
        class Iterator 
        {
            private:
                Node* current; // ссылка на текущий узел, на котором находится итератор
                
            public:
                // условие: Итератор должен соответствовать std::forward_iterator_tag. 
                using iterator_category = std::forward_iterator_tag;
                
                using pointer = T*;
                using reference = T&;
                
                Iterator(Node* node): current(node){}
                
                reference operator*() const{ 
                    return current->data; 
                }
                pointer operator->() const{ 
                    return &(current->data); 
                }
                
                Iterator& operator++() {
                    if (current) {
                        current = current->next;
                    }
                    return *this;
                }
                
                Iterator operator++(int) {
                    Iterator i = *this;
                    (*this)++;
                    return i;
                }
                
                bool operator==(const Iterator& other) const {
                    return current == other.current;
                }
                
                bool operator!=(const Iterator& other) const {
                    return current != other.current;
                }
        };
        
        Queue(std::pmr::memory_resource* mr = std::pmr::get_default_resource());
        ~Queue();
        
        
        void push(const T& value); // пушим lvalue
        void push(T&& value); // пушим rvalue
        void pop(); // удаление элемент из очереди
        T& front(); // получаем ссылку на голову очереди (первый элмент)
        const T& front() const;  // получаем константную ссылку на голову очереди (первый элмент)
        bool empty() const; // проверка на пустоту очереди
        size_t size() const; // функция для получения размера очереди
        
        Iterator begin() { 
            return Iterator(head);
        }
        Iterator end() { 
            return Iterator(nullptr); 
        }
};


template <typename T>
Queue<T>::Queue(std::pmr::memory_resource* mr): head(nullptr), tail(nullptr), size_(0), allocator(mr){}

template <typename T>
Queue<T>::~Queue() {
    while (!empty()) {
        pop();
    }
}

template <typename T>
void Queue<T>::push(const T& value) {
    Node* new_node = allocator.allocate(1);
    std::allocator_traits<decltype(allocator)>::construct(allocator, new_node, value);
    
    if (tail) {
        tail->next = new_node;
        tail = new_node;
    } else {
        head = tail = new_node;
    }
    size_++;
}

template <typename T>
void Queue<T>::push(T&& value) {
    Node* new_node = allocator.allocate(1);
    std::allocator_traits<decltype(allocator)>::construct(allocator, new_node, std::move(value));
    
    if (tail) {
        tail->next = new_node;
        tail = new_node;
    } else {
        tail = new_node;
        head = tail;
    }
    size_++;
}


template <typename T>
void Queue<T>::pop() {
    if (empty()) {
        throw std::runtime_error("Очередь пуста");
    }
    Node* old_head = head;
    head = head->next;
    
    if (!head) {
        tail = nullptr;
    }
    allocator.destroy(old_head);
    allocator.deallocate(old_head, 1);
    size_--;
}

template <typename T>
T& Queue<T>::front() {
    if (empty()) {
        throw std::runtime_error("Очередь пуста");
    }
    return head->data;
}


template <typename T>
const T& Queue<T>::front()const{
    if (empty()) {
        throw std::runtime_error("Очередь пуста");
    }
    return head->data;
}

template <typename T>
bool Queue<T>::empty() const{
    return size_ == 0;
}

template <typename T>
size_t Queue<T>::size() const{
    return size_;
}

