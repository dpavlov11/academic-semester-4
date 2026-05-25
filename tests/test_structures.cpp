#include <gtest/gtest.h>
#include "structures.h"

#include <queue>      // для std::queue
#include <set>        // для std::set
#include <vector>     // для std::vector (вспомогательно)
#include <algorithm>  // для std::make_heap и т.п.

// ==========================================
// Рабочие заглушки (stub-реализации) для тестирования
// ==========================================

// 1. Очередь на основе std::queue
template <typename T>
class MyQueue : public Queue<T> {
private:
    std::queue<T> data;
public:
    void push(const T& value) override {
        data.push(value);
    }
    void pop() override {
        if (!data.empty()) data.pop();
    }
    T front() const override {
        if (data.empty()) throw std::runtime_error("Queue is empty");
        return data.front();
    }
    bool empty() const override {
        return data.empty();
    }
    size_t size() const override {
        return data.size();
    }
};

// 2. Куча (max-heap) на основе std::priority_queue
template <typename T>
class MyHeap : public Heap<T> {
private:
    std::priority_queue<T> data; // по умолчанию max-heap
public:
    void push(const T& value) override {
        data.push(value);
    }
    void pop() override {
        if (!data.empty()) data.pop();
    }
    T top() const override {
        if (data.empty()) throw std::runtime_error("Heap is empty");
        return data.top();
    }
    bool empty() const override {
        return data.empty();
    }
    size_t size() const override {
        return data.size();
    }
};

// 3. Бинарное дерево поиска на основе std::set (отсортированное множество)
template <typename T>
class MyBinaryTree : public BinaryTree<T> {
private:
    std::set<T> data;
public:
    void push(const T& value) override {
        data.insert(value);
    }
    void pop(const T& value) override {
        data.erase(value);
    }
    bool search(const T& value) const override {
        return data.find(value) != data.end();
    }
    bool empty() const override {
        return data.empty();
    }
    size_t size() const override {
        return data.size();
    }
};

// ==========================================
// 1. Тесты для Класса Очереди (Queue)
// ==========================================
class QueueTest : public ::testing::Test {
protected:
    MyQueue<int> q;
};

TEST_F(QueueTest, PushAndPopElements) {
    EXPECT_TRUE(q.empty());

    q.push(10);
    q.push(20);
    EXPECT_EQ(q.size(), 2);
    EXPECT_EQ(q.front(), 10);

    q.pop();
    EXPECT_EQ(q.front(), 20);
    q.pop();
    EXPECT_TRUE(q.empty());
}

TEST_F(QueueTest, FrontThrowsWhenEmpty) {
    EXPECT_THROW(q.front(), std::runtime_error);
}

// ==========================================
// 2. Тесты для Класса Кучи (Heap)
// ==========================================
class HeapTest : public ::testing::Test {
protected:
    MyHeap<int> heap;
};

TEST_F(HeapTest, PushAndPopMaintainsOrder) {
    EXPECT_TRUE(heap.empty());

    heap.push(5);
    heap.push(15);
    heap.push(10);
    heap.push(3);

    EXPECT_EQ(heap.size(), 4);
    EXPECT_EQ(heap.top(), 15);   // максимум

    heap.pop();                  // удаляем 15
    EXPECT_EQ(heap.top(), 10);
    heap.pop();                  // удаляем 10
    EXPECT_EQ(heap.top(), 5);
}

TEST_F(HeapTest, TopThrowsWhenEmpty) {
    EXPECT_THROW(heap.top(), std::runtime_error);
}

// ==========================================
// 3. Тесты для Класса Бинарного Дерева (BinaryTree)
// ==========================================
class BinaryTreeTest : public ::testing::Test {
protected:
    MyBinaryTree<int> tree;
};

TEST_F(BinaryTreeTest, PushAndSearchElements) {
    EXPECT_FALSE(tree.search(42));
    EXPECT_TRUE(tree.empty());

    tree.push(42);
    EXPECT_TRUE(tree.search(42));
    EXPECT_EQ(tree.size(), 1);

    tree.push(10);
    tree.push(100);
    EXPECT_TRUE(tree.search(10));
    EXPECT_TRUE(tree.search(100));
    EXPECT_EQ(tree.size(), 3);
}

TEST_F(BinaryTreeTest, PopRemovesElement) {
    tree.push(5);
    tree.push(3);
    tree.push(7);
    EXPECT_TRUE(tree.search(3));
    tree.pop(3);
    EXPECT_FALSE(tree.search(3));
    EXPECT_EQ(tree.size(), 2);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}