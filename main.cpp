// #include "pch.h"
#include <gtest/gtest.h>
#include <stdexcept>
#include <vector>
#include <string>

// ============================================================
// Minimal in-header implementations for demonstration purposes
// ============================================================

// ── Queue (FIFO) using two stacks ────────────────────────────
template <typename T>
class Queue {
    std::vector<T> inbox, outbox;
    void transfer() {
        if (outbox.empty())
            while (!inbox.empty()) { outbox.push_back(inbox.back()); inbox.pop_back(); }
    }
public:
    void push(const T& val) { inbox.push_back(val); }
    void pop() {
        transfer();
        if (outbox.empty()) throw std::underflow_error("Queue is empty");
        outbox.pop_back();
    }
    T& front() {
        transfer();
        if (outbox.empty()) throw std::underflow_error("Queue is empty");
        return outbox.back();
    }
    bool empty() const { return inbox.empty() && outbox.empty(); }
    std::size_t size() const { return inbox.size() + outbox.size(); }
};

// ── MaxHeap ──────────────────────────────────────────────────
template <typename T>
class MaxHeap {
    std::vector<T> data;
    void siftUp(int i) {
        while (i > 0 && data[(i - 1) / 2] < data[i]) {
            std::swap(data[i], data[(i - 1) / 2]);
            i = (i - 1) / 2;
        }
    }
    void siftDown(int i) {
        int n = (int)data.size();
        while (true) {
            int largest = i, l = 2*i+1, r = 2*i+2;
            if (l < n && data[l] > data[largest]) largest = l;
            if (r < n && data[r] > data[largest]) largest = r;
            if (largest == i) break;
            std::swap(data[i], data[largest]);
            i = largest;
        }
    }
public:
    void push(const T& val) { data.push_back(val); siftUp((int)data.size() - 1); }
    void pop() {
        if (data.empty()) throw std::underflow_error("Heap is empty");
        data[0] = data.back(); data.pop_back();
        if (!data.empty()) siftDown(0);
    }
    const T& top() const {
        if (data.empty()) throw std::underflow_error("Heap is empty");
        return data[0];
    }
    bool empty() const { return data.empty(); }
    std::size_t size() const { return data.size(); }
};

// ── BinarySearchTree ─────────────────────────────────────────
template <typename T>
class BST {
    struct Node { T val; Node *left{}, *right{}; Node(T v): val(v) {} };
    Node* root{};
    Node* insert(Node* n, T v) {
        if (!n) return new Node(v);
        if (v < n->val) n->left  = insert(n->left,  v);
        else if (v > n->val) n->right = insert(n->right, v);
        return n;
    }
    bool search(Node* n, T v) const {
        if (!n) return false;
        if (v == n->val) return true;
        return v < n->val ? search(n->left, v) : search(n->right, v);
    }
    void inorder(Node* n, std::vector<T>& out) const {
        if (!n) return;
        inorder(n->left, out); out.push_back(n->val); inorder(n->right, out);
    }
    void destroy(Node* n) { if (n) { destroy(n->left); destroy(n->right); delete n; } }
public:
    BST() = default;
    ~BST() { destroy(root); }
    void push(T v)             { root = insert(root, v); }
    bool search(T v) const     { return search(root, v); }
    std::vector<T> inorder()   const { std::vector<T> r; inorder(root, r); return r; }
};


// ============================================================
//  КЕЙС-ЗАДАЧА №4 — Юнит-тесты с использованием Google Test
//  Практика 2025
// ============================================================

// ════════════════════════════════════════════════════════════
//  1. Тесты класса Queue (FIFO) — функции push и pop
// ════════════════════════════════════════════════════════════

// Тест: после push элемент доступен через front()
TEST(QueueTest, PushMakesElementAccessible) {
    Queue<int> q;
    q.push(42);
    EXPECT_EQ(q.front(), 42);
}

// Тест: push нескольких элементов — порядок FIFO сохраняется
TEST(QueueTest, PushPreservesFIFOOrder) {
    Queue<int> q;
    q.push(1);
    q.push(2);
    q.push(3);
    EXPECT_EQ(q.front(), 1);
    q.pop();
    EXPECT_EQ(q.front(), 2);
    q.pop();
    EXPECT_EQ(q.front(), 3);
}

// Тест: pop уменьшает размер очереди
TEST(QueueTest, PopDecrementsSize) {
    Queue<int> q;
    q.push(10);
    q.push(20);
    EXPECT_EQ(q.size(), 2u);
    q.pop();
    EXPECT_EQ(q.size(), 1u);
}

// Тест: pop из пустой очереди бросает исключение
TEST(QueueTest, PopFromEmptyThrows) {
    Queue<int> q;
    EXPECT_THROW(q.pop(), std::underflow_error);
}

// Тест: front() из пустой очереди бросает исключение
TEST(QueueTest, FrontFromEmptyThrows) {
    Queue<int> q;
    EXPECT_THROW(q.front(), std::underflow_error);
}

// Тест: empty() корректно отражает состояние
TEST(QueueTest, EmptyReturnsTrueWhenQueueIsEmpty) {
    Queue<int> q;
    EXPECT_TRUE(q.empty());
    q.push(5);
    EXPECT_FALSE(q.empty());
    q.pop();
    EXPECT_TRUE(q.empty());
}

// Тест: очередь корректно работает со строками
TEST(QueueTest, WorksWithStrings) {
    Queue<std::string> q;
    q.push("hello");
    q.push("world");
    EXPECT_EQ(q.front(), "hello");
    q.pop();
    EXPECT_EQ(q.front(), "world");
}


// ════════════════════════════════════════════════════════════
//  2. Тесты класса MaxHeap — функции pop и push
// ════════════════════════════════════════════════════════════

// Тест: после push максимальный элемент доступен через top()
TEST(MaxHeapTest, PushMakesTopAccessible) {
    MaxHeap<int> h;
    h.push(7);
    EXPECT_EQ(h.top(), 7);
}

// Тест: push нескольких элементов — top() всегда максимум
TEST(MaxHeapTest, TopIsAlwaysMaximum) {
    MaxHeap<int> h;
    h.push(3);
    h.push(15);
    h.push(7);
    EXPECT_EQ(h.top(), 15);
}

// Тест: pop удаляет максимальный элемент
TEST(MaxHeapTest, PopRemovesMaximum) {
    MaxHeap<int> h;
    h.push(5);
    h.push(9);
    h.push(2);
    h.pop();
    EXPECT_EQ(h.top(), 5);
}

// Тест: последовательный pop возвращает элементы в порядке убывания
TEST(MaxHeapTest, PopYieldsDescendingOrder) {
    MaxHeap<int> h;
    std::vector<int> input = {4, 1, 8, 3, 6};
    for (int v : input) h.push(v);
    std::vector<int> result;
    while (!h.empty()) { result.push_back(h.top()); h.pop(); }
    EXPECT_EQ(result, (std::vector<int>{8, 6, 4, 3, 1}));
}

// Тест: pop из пустой кучи бросает исключение
TEST(MaxHeapTest, PopFromEmptyThrows) {
    MaxHeap<int> h;
    EXPECT_THROW(h.pop(), std::underflow_error);
}

// Тест: top() из пустой кучи бросает исключение
TEST(MaxHeapTest, TopFromEmptyThrows) {
    MaxHeap<int> h;
    EXPECT_THROW(h.top(), std::underflow_error);
}

// Тест: size() корректно отражает количество элементов
TEST(MaxHeapTest, SizeTracksElements) {
    MaxHeap<int> h;
    EXPECT_EQ(h.size(), 0u);
    h.push(1);
    h.push(2);
    EXPECT_EQ(h.size(), 2u);
    h.pop();
    EXPECT_EQ(h.size(), 1u);
}


// ════════════════════════════════════════════════════════════
//  3. Тесты класса BST — функции push и search
// ════════════════════════════════════════════════════════════

// Тест: после push элемент находится через search()
TEST(BSTTest, PushMakesElementSearchable) {
    BST<int> t;
    t.push(10);
    EXPECT_TRUE(t.search(10));
}

// Тест: search() возвращает false для отсутствующего элемента
TEST(BSTTest, SearchReturnsFalseForMissingElement) {
    BST<int> t;
    t.push(5);
    EXPECT_FALSE(t.search(99));
}

// Тест: push нескольких элементов — все находятся через search()
TEST(BSTTest, MultipleInsertionsAllSearchable) {
    BST<int> t;
    std::vector<int> vals = {8, 3, 10, 1, 6, 14};
    for (int v : vals) t.push(v);
    for (int v : vals) EXPECT_TRUE(t.search(v));
}

// Тест: inorder обход возвращает элементы в отсортированном порядке
TEST(BSTTest, InorderReturnsSortedSequence) {
    BST<int> t;
    for (int v : {5, 2, 8, 1, 4, 7, 9}) t.push(v);
    EXPECT_EQ(t.inorder(), (std::vector<int>{1, 2, 4, 5, 7, 8, 9}));
}

// Тест: дублирующийся push не создаёт второй узел (BST-семантика)
TEST(BSTTest, DuplicatePushDoesNotCreateDuplicate) {
    BST<int> t;
    t.push(5);
    t.push(5);
    EXPECT_EQ(t.inorder().size(), 1u);
}

// Тест: search() на пустом дереве возвращает false
TEST(BSTTest, SearchOnEmptyTreeReturnsFalse) {
    BST<int> t;
    EXPECT_FALSE(t.search(42));
}

// Тест: push в уже существующем дереве сохраняет порядок
TEST(BSTTest, PushIntoExistingTreeMaintainsOrder) {
    BST<int> t;
    t.push(10);
    t.push(5);
    t.push(15);
    t.push(3);
    std::vector<int> expected = {3, 5, 10, 15};
    EXPECT_EQ(t.inorder(), expected);
}


// ════════════════════════════════════════════════════════════
//  main
// ════════════════════════════════════════════════════════════
int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
