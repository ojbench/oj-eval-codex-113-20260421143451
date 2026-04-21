// Only allowed headers: cstdio and iostream
#include <cstdio>
#include <iostream>

template <typename T>
class LinkedList {
protected:
    struct Node {
        T val;
        Node* next;
        Node(const T& v, Node* n = nullptr) : val(v), next(n) {}
    };

    Node* head;
    Node* tail;
    int n;

    void clear() {
        Node* cur = head;
        while (cur) {
            Node* nx = cur->next;
            delete cur;
            cur = nx;
        }
        head = tail = nullptr;
        n = 0;
    }

public:
    // Default constructor
    LinkedList() : head(nullptr), tail(nullptr), n(0) {}

    // Copy constructor
    LinkedList(const LinkedList& other) : head(nullptr), tail(nullptr), n(0) {
        Node* cur = other.head;
        while (cur) {
            pushBack(cur->val);
            cur = cur->next;
        }
    }

    // Virtual destructor to ensure proper cleanup through base pointer
    virtual ~LinkedList() { clear(); }

    // Non-virtual required methods
    void pushFront(const T& val) {
        Node* node = new Node(val, head);
        head = node;
        if (!tail) tail = node;
        ++n;
    }

    void pushBack(const T& val) {
        Node* node = new Node(val, nullptr);
        if (!tail) {
            head = tail = node;
        } else {
            tail->next = node;
            tail = node;
        }
        ++n;
    }

    T popFront() {
        if (!head) return T();
        Node* node = head;
        T ret = node->val;
        head = head->next;
        if (!head) tail = nullptr;
        delete node;
        --n;
        return ret;
    }

    T popBack() {
        if (!head) return T();
        if (head == tail) {
            T ret = head->val;
            delete head;
            head = tail = nullptr;
            --n;
            return ret;
        }
        Node* prev = head;
        while (prev->next != tail) prev = prev->next;
        T ret = tail->val;
        delete tail;
        tail = prev;
        tail->next = nullptr;
        --n;
        return ret;
    }

    int size() const { return n; }

    void print() const {
        Node* cur = head;
        while (cur) {
            std::cout << cur->val << ' ';
            cur = cur->next;
        }
        std::cout << '\n';
    }

    // Declared virtual interface (will be overridden in derived classes)
    virtual const char* name() const { return "LinkedList"; }
    virtual T peak() const { return T(); }
    virtual T pop() { return T(); }
    virtual void push(T) {}
};

template <typename T>
class Stack : public LinkedList<T> {
public:
    using Base = LinkedList<T>;
    using Node = typename Base::Node;

    Stack() : Base() {}
    Stack(const Stack& other) : Base(other) {}
    ~Stack() override = default;

    const char* name() const override { return "Stack"; }
    T peak() const override { return this->head ? this->head->val : T(); }
    T pop() override { return this->popFront(); }
    void push(T val) override { this->pushFront(val); }
};

template <typename T>
class Queue : public LinkedList<T> {
public:
    using Base = LinkedList<T>;
    using Node = typename Base::Node;

    Queue() : Base() {}
    Queue(const Queue& other) : Base(other) {}
    ~Queue() override = default;

    const char* name() const override { return "Queue"; }
    T peak() const override { return this->head ? this->head->val : T(); }
    T pop() override { return this->popFront(); }
    void push(T val) override { this->pushBack(val); }
};

