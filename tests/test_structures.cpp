#include <gtest/gtest.h>
#include "structures.h"

// ==========================================
// Заглушки реализаций интерфейсов (Stub-классы)
// ==========================================

template <typename T>
class MyQueue : public Queue<T> {
public:
    void push(const T& value) override { (void)value; }
    void pop() override {}
    T front() const override { return T(); }
    bool empty() const override { return true; }
    size_t size() const override { return 0; }
};

template <typename T>
class MyHeap : public Heap<T> {
public:
    void push(const T& value) override { (void)value; }
    void pop() override {}
    T top() const override { return T(); }
    bool empty() const override { return true; }
    size_t size() const override { return 0; }
};

template <typename T>
class MyBinaryTree : public BinaryTree<T> {
public:
    void push(const T& value) override { (void)value; }
    void pop(const T& value) override { (void)value; }
    bool search(const T& value) const override { (void)value; return false; }
    bool empty() const override { return true; }
    size_t size() const override { return 0; }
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

    EXPECT_EQ(heap.size(), 3);
    EXPECT_EQ(heap.top(), 15);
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

    tree.push(42);
    EXPECT_TRUE(tree.search(42));
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}