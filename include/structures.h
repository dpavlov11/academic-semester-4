#ifndef STRUCTURES_H
#define STRUCTURES_H

#include <stdexcept>

// 1. Класс Очереди (Queue)
template <typename T>
class Queue {
public:
    virtual ~Queue() = default;
    virtual void push(const T& value) = 0;
    virtual void pop() = 0;
    virtual T front() const = 0; // Необходим, чтобы проверять значение на вершине
    virtual bool empty() const = 0;
    virtual size_t size() const = 0;
};

// 2. Класс Кучи (Heap / Binary Heap)
template <typename T>
class Heap {
public:
    virtual ~Heap() = default;
    virtual void push(const T& value) = 0;
    virtual void pop() = 0;
    virtual T top() const = 0; // Необходим для проверки корня кучи
    virtual bool empty() const = 0;
    virtual size_t size() const = 0;
};

// 3. Класс Бинарного Дерева Поиска (Binary Search Tree)
template <typename T>
class BinaryTree {
public:
    virtual ~BinaryTree() = default;
    virtual void push(const T& value) = 0;
    virtual void pop(const T& value) = 0; // По условию pop, обычно удаляет элемент
    virtual bool search(const T& value) const = 0;
    virtual bool empty() const = 0;
    virtual size_t size() const = 0;
};

#endif // STRUCTURES_H