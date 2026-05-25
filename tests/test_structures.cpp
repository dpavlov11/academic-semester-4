#include <gtest/gtest.h>
#include "structures.h"

// В реальном проекте здесь должны быть подключения ваших реализаций, например:
// #include "my_queue.h"
// Для корректности компиляции тестов ниже подразумевается, 
// что MyQueue, MyHeap и MyBinaryTree — это готовые классы, наследующие интерфейсы.

// Представим гипотетические реализации для демонстрации синтаксиса тестов:
template <typename T> class MyQueue : public Queue<T> { /* ... */ };
template <typename T> class MyHeap : public Heap<T> { /* ... */ };
template <typename T> class MyBinaryTree : public BinaryTree<T> { /* ... */ };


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
    EXPECT_EQ(q.front(), 10); // Первым пришел — первым ушел (FIFO)

    q.pop();
    EXPECT_EQ(q.front(), 20);
    
    q.pop();
    EXPECT_TRUE(q.empty());
}

TEST_F(QueueTest, PopFromEmptyQueueThrows) {
    EXPECT_ANY_THROW(q.pop()); // Проверка обработки ошибки при pop из пустой очереди
}


// ==========================================
// 2. Тесты для Класса Кучи (Heap)
// ==========================================
class HeapTest : public ::testing::Test {
protected:
    MyHeap<int> heap; // Предположим, что это Max-Heap
};

TEST_F(HeapTest, PushAndPopMaintainsOrder) {
    EXPECT_TRUE(heap.empty());

    heap.push(5);
    heap.push(15);
    heap.push(10);

    EXPECT_EQ(heap.size(), 3);
    EXPECT_EQ(heap.top(), 15); // Наибольший элемент на вершине

    heap.pop();
    EXPECT_EQ(heap.top(), 10); // Следующий по величине элемент

    heap.pop();
    EXPECT_EQ(heap.top(), 5);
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
    tree.push(15);
    tree.push(80);

    EXPECT_TRUE(tree.search(42));
    EXPECT_TRUE(tree.search(15));
    EXPECT_TRUE(tree.search(80));
    EXPECT_FALSE(tree.search(99)); // Элемент, который не добавляли
}

TEST_F(BinaryTreeTest, PopElements) {
    tree.push(50);
    tree.push(30);
    
    EXPECT_TRUE(tree.search(30));
    
    tree.pop(30); // Удаление узла
    EXPECT_FALSE(tree.search(30));
    EXPECT_TRUE(tree.search(50)); // Корневой элемент остался
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}