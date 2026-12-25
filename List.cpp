#include "List.hpp"
#include <stdexcept>
#include <cassert>

#ifndef NDEBUG
#define DEBUG_CHECK() assert(verify())
#else
#define DEBUG_CHECK() ((void)0)
#endif

void List::init() {
    sentinel_.next = sentinel_.prev = &sentinel_;
    size_ = 0;
}

List::Node* List::nodeAt(std::size_t pos) {
    if (pos * 2 <= size_) {
        Node* cur = sentinel_.next;
        for (std::size_t i = 0; i < pos; ++i) cur = cur->next;
        return cur;
    }
    Node* cur = &sentinel_;
    for (std::size_t i = size_; i > pos; --i) cur = cur->prev;
    return cur;
}

void List::linkBefore(Node* target, int value) {
    Node* n = new Node(value);
    n->next = target;
    n->prev = target->prev;
    target->prev->next = n;
    target->prev = n;
    ++size_;
}

void List::unlink(Node* n) {
    n->prev->next = n->next;
    n->next->prev = n->prev;
    delete n;
    --size_;
}

int List::detach(Node* n) {
    int v = n->value;
    unlink(n);
    return v;
}

void List::requireNotEmpty() const {
    if (size_ == 0) throw std::out_of_range("список пуст");
}

#ifndef NDEBUG
bool List::verify() const {
    std::size_t fwd = 0;
    const Node* cur = &sentinel_;
    do {
        const Node* n = cur->next;
        if (!n || n->prev != cur) return false;
        cur = n;
        if (++fwd > size_ + 1) return false;
    } while (cur != &sentinel_);
    if (fwd != size_ + 1) return false;

    std::size_t bwd = 0;
    cur = &sentinel_;
    do {
        const Node* p = cur->prev;
        if (!p || p->next != cur) return false;
        cur = p;
        if (++bwd > size_ + 1) return false;
    } while (cur != &sentinel_);
    return bwd == size_ + 1;
}
#endif

List::List() {
    init();
}

List::List(const List& o) {
    init();
    for (const Node* p = o.sentinel_.next; p != &o.sentinel_; p = p->next)
        push_back(p->value);
}

List& List::operator=(const List& o) {
    if (this == &o) return *this;
    clear();
    for (const Node* p = o.sentinel_.next; p != &o.sentinel_; p = p->next)
        push_back(p->value);
    return *this;
}

List::~List() {
    clear();
}

void List::clear() {
    Node* p = sentinel_.next;
    while (p != &sentinel_) {
        Node* nx = p->next;
        delete p;
        p = nx;
    }
    init();
}

void List::push_front(int v) {
    linkBefore(sentinel_.next, v);
    DEBUG_CHECK();
}

void List::push_back(int v) {
    linkBefore(&sentinel_, v);
    DEBUG_CHECK();
}

void List::insert(std::size_t pos, int v) {
    if (pos > size_) throw std::out_of_range("insert: позиция вне списка");
    linkBefore(nodeAt(pos), v);              // 0 и size_ — без ветвлений
    DEBUG_CHECK();
}

int List::pop_front() {
    requireNotEmpty();
    int v = detach(sentinel_.next);
    DEBUG_CHECK();
    return v;
}

int List::pop_back() {
    requireNotEmpty();
    int v = detach(sentinel_.prev);
    DEBUG_CHECK();
    return v;
}

int List::erase(std::size_t pos) {
    if (pos >= size_) throw std::out_of_range("erase: позиция вне списка");
    int v = detach(nodeAt(pos));
    DEBUG_CHECK();
    return v;
}

void List::forEach(const std::function<void(int)>& f) const {
    for (const Node* p = sentinel_.next; p != &sentinel_; p = p->next) f(p->value);
}

void List::forEachReverse(const std::function<void(int)>& f) const {
    for (const Node* p = sentinel_.prev; p != &sentinel_; p = p->prev) f(p->value);
}

std::size_t List::size() const {
    return size_;
}

bool List::empty() const {
    return size_ == 0;
}