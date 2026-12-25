#ifndef LIST_HPP
#define LIST_HPP

#include <cstddef>
#include <functional>

class List {
    struct Node {
        int value = 0;
        Node* prev = nullptr;
        Node* next = nullptr;
        Node() = default;
        explicit Node(int v) : value(v) {}
    };

    Node sentinel_;
    std::size_t size_ = 0;

    void init();
    Node* nodeAt(std::size_t pos);
    void linkBefore(Node* target, int value);
    void unlink(Node* n);
    int detach(Node* n);
    void requireNotEmpty() const;

#ifndef NDEBUG
    bool verify() const;
#endif

public:
    List();
    List(const List& o);
    List& operator=(const List& o);
    ~List();

    void clear();

    void push_front(int v);
    void push_back(int v);
    void insert(std::size_t pos, int v);

    int pop_front();
    int pop_back();
    int erase(std::size_t pos);

    void forEach(const std::function<void(int)>& f) const;
    void forEachReverse(const std::function<void(int)>& f) const;

    std::size_t size() const;
    bool empty() const;
};

#endif