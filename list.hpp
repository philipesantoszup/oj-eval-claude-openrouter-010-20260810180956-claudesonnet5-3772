#ifndef SJTU_LIST_HPP
#define SJTU_LIST_HPP

#include "exceptions.hpp"
#include "algorithm.hpp"

#include <climits>
#include <cstddef>

namespace sjtu {
/**
 * a data container like std::list
 * allocate random memory addresses for data and they are doubly-linked in a list.
 */
template<typename T>
class list {
protected:
    class node {
    public:
        node *prev;
        node *next;
        T *data;

        node() : prev(nullptr), next(nullptr), data(nullptr) {}

        explicit node(const T &value) : prev(nullptr), next(nullptr), data(nullptr) {
            data = new T(value);
        }

        ~node() {
            if (data != nullptr) delete data;
        }
    };

protected:
    node *head;
    node *tail;
    size_t sz;

    /**
     * insert node cur before node pos
     * return the inserted node cur
     */
    node *insert(node *pos, node *cur) {
        node *p = pos->prev;
        cur->prev = p;
        cur->next = pos;
        p->next = cur;
        pos->prev = cur;
        ++sz;
        return cur;
    }
    /**
     * remove node pos from list (no need to delete the node)
     * return the removed node pos
     */
    node *erase(node *pos) {
        node *p = pos->prev;
        node *n = pos->next;
        p->next = n;
        n->prev = p;
        --sz;
        return pos;
    }

public:
    class const_iterator;
    class iterator {
        friend class list;
    private:
        node *cur;
        const list *owner;

    public:
        iterator() : cur(nullptr), owner(nullptr) {}
        iterator(node *cur, const list *owner) : cur(cur), owner(owner) {}

        /**
         * iter++
         */
        iterator operator++(int) {
            if (cur == nullptr || cur == owner->tail)
                throw invalid_iterator();
            iterator tmp = *this;
            cur = cur->next;
            return tmp;
        }
        /**
         * ++iter
         */
        iterator & operator++() {
            if (cur == nullptr || cur == owner->tail)
                throw invalid_iterator();
            cur = cur->next;
            return *this;
        }
        /**
         * iter--
         */
        iterator operator--(int) {
            if (cur == nullptr || cur == owner->head->next)
                throw invalid_iterator();
            iterator tmp = *this;
            cur = cur->prev;
            return tmp;
        }
        /**
         * --iter
         */
        iterator & operator--() {
            if (cur == nullptr || cur == owner->head->next)
                throw invalid_iterator();
            cur = cur->prev;
            return *this;
        }
        /**
         * TODO *it
         * remember to throw if iterator is invalid
         */
        T & operator *() const {
            if (cur == nullptr || cur == owner->head || cur == owner->tail)
                throw invalid_iterator();
            return *(cur->data);
        }
        /**
         * TODO it->field
         * remember to throw if iterator is invalid
         */
        T * operator ->() const {
            if (cur == nullptr || cur == owner->head || cur == owner->tail)
                throw invalid_iterator();
            return cur->data;
        }
        /**
         * a operator to check whether two iterators are same (pointing to the same memory).
         */
        bool operator==(const iterator &rhs) const {
            return cur == rhs.cur;
        }
        bool operator==(const const_iterator &rhs) const {
            return cur == rhs.cur;
        }
        /**
         * some other operator for iterator.
         */
        bool operator!=(const iterator &rhs) const {
            return cur != rhs.cur;
        }
        bool operator!=(const const_iterator &rhs) const {
            return cur != rhs.cur;
        }
    };
    /**
     * TODO
     * has same function as iterator, just for a const object.
     * should be able to construct from an iterator.
     */
    class const_iterator {
        friend class list;
    private:
        node *cur;
        const list *owner;

    public:
        const_iterator() : cur(nullptr), owner(nullptr) {}
        const_iterator(node *cur, const list *owner) : cur(cur), owner(owner) {}
        const_iterator(const iterator &other) : cur(other.cur), owner(other.owner) {}

        const_iterator operator++(int) {
            if (cur == nullptr || cur == owner->tail)
                throw invalid_iterator();
            const_iterator tmp = *this;
            cur = cur->next;
            return tmp;
        }
        const_iterator & operator++() {
            if (cur == nullptr || cur == owner->tail)
                throw invalid_iterator();
            cur = cur->next;
            return *this;
        }
        const_iterator operator--(int) {
            if (cur == nullptr || cur == owner->head->next)
                throw invalid_iterator();
            const_iterator tmp = *this;
            cur = cur->prev;
            return tmp;
        }
        const_iterator & operator--() {
            if (cur == nullptr || cur == owner->head->next)
                throw invalid_iterator();
            cur = cur->prev;
            return *this;
        }
        const T & operator *() const {
            if (cur == nullptr || cur == owner->head || cur == owner->tail)
                throw invalid_iterator();
            return *(cur->data);
        }
        const T * operator ->() const {
            if (cur == nullptr || cur == owner->head || cur == owner->tail)
                throw invalid_iterator();
            return cur->data;
        }
        bool operator==(const iterator &rhs) const {
            return cur == rhs.cur;
        }
        bool operator==(const const_iterator &rhs) const {
            return cur == rhs.cur;
        }
        bool operator!=(const iterator &rhs) const {
            return cur != rhs.cur;
        }
        bool operator!=(const const_iterator &rhs) const {
            return cur != rhs.cur;
        }
    };

    /**
     * TODO Constructs
     * Atleast two: default constructor, copy constructor
     */
    list() {
        head = new node();
        tail = new node();
        head->next = tail;
        tail->prev = head;
        sz = 0;
    }
    list(const list &other) {
        head = new node();
        tail = new node();
        head->next = tail;
        tail->prev = head;
        sz = 0;
        for (node *p = other.head->next; p != other.tail; p = p->next)
            push_back(*(p->data));
    }
    /**
     * TODO Destructor
     */
    virtual ~list() {
        clear();
        delete head;
        delete tail;
    }
    /**
     * TODO Assignment operator
     */
    list &operator=(const list &other) {
        if (this == &other) return *this;
        clear();
        for (node *p = other.head->next; p != other.tail; p = p->next)
            push_back(*(p->data));
        return *this;
    }
    /**
     * access the first / last element
     * throw container_is_empty when the container is empty.
     */
    const T & front() const {
        if (sz == 0) throw container_is_empty();
        return *(head->next->data);
    }
    const T & back() const {
        if (sz == 0) throw container_is_empty();
        return *(tail->prev->data);
    }
    /**
     * returns an iterator to the beginning.
     */
    iterator begin() {
        return iterator(head->next, this);
    }
    const_iterator cbegin() const {
        return const_iterator(head->next, this);
    }
    /**
     * returns an iterator to the end.
     */
    iterator end() {
        return iterator(tail, this);
    }
    const_iterator cend() const {
        return const_iterator(tail, this);
    }
    /**
     * checks whether the container is empty.
     */
    virtual bool empty() const {
        return sz == 0;
    }
    /**
     * returns the number of elements
     */
    virtual size_t size() const {
        return sz;
    }

    /**
     * clears the contents
     */
    virtual void clear() {
        node *p = head->next;
        while (p != tail) {
            node *nxt = p->next;
            delete p;
            p = nxt;
        }
        head->next = tail;
        tail->prev = head;
        sz = 0;
    }
    /**
     * insert value before pos (pos may be the end() iterator)
     * return an iterator pointing to the inserted value
     * throw if the iterator is invalid
     */
    virtual iterator insert(iterator pos, const T &value) {
        if (pos.owner != this || pos.cur == nullptr)
            throw invalid_iterator();
        node *cur = new node(value);
        insert(pos.cur, cur);
        return iterator(cur, this);
    }
    /**
     * remove the element at pos (the end() iterator is invalid)
     * returns an iterator pointing to the following element, if pos pointing to the last element, end() will be returned.
     * throw if the container is empty, the iterator is invalid
     */
    virtual iterator erase(iterator pos) {
        if (sz == 0)
            throw container_is_empty();
        if (pos.owner != this || pos.cur == nullptr || pos.cur == head || pos.cur == tail)
            throw invalid_iterator();
        node *nxt = pos.cur->next;
        erase(pos.cur);
        delete pos.cur;
        return iterator(nxt, this);
    }
    /**
     * adds an element to the end
     */
    void push_back(const T &value) {
        node *cur = new node(value);
        insert(tail, cur);
    }
    /**
     * removes the last element
     * throw when the container is empty.
     */
    void pop_back() {
        if (sz == 0) throw container_is_empty();
        node *p = tail->prev;
        erase(p);
        delete p;
    }
    /**
     * inserts an element to the beginning.
     */
    void push_front(const T &value) {
        node *cur = new node(value);
        insert(head->next, cur);
    }
    /**
     * removes the first element.
     * throw when the container is empty.
     */
    void pop_front() {
        if (sz == 0) throw container_is_empty();
        node *p = head->next;
        erase(p);
        delete p;
    }
    /**
     * sort the values in ascending order with operator< of T
     */
    void sort() {
        if (sz < 2) return;
        T **arr = new T*[sz];
        size_t idx = 0;
        for (node *p = head->next; p != tail; p = p->next)
            arr[idx++] = p->data;
        sjtu::sort<T*>(arr, arr + sz, [](T * const &a, T * const &b) -> bool {
            return *a < *b;
        });
        node *p = head->next;
        for (size_t i = 0; i < sz; ++i, p = p->next)
            p->data = arr[i];
        delete[] arr;
    }
    /**
     * merge two sorted lists into one (both in ascending order)
     * compare with operator< of T
     * container other becomes empty after the operation
     * for equivalent elements in the two lists, the elements from *this shall always precede the elements from other
     * the order of equivalent elements of *this and other does not change.
     * no elements are copied or moved
     */
    void merge(list &other) {
        if (&other == this) return;
        node *a = head->next;
        node *b = other.head->next;
        while (a != tail && b != other.tail) {
            if (*(b->data) < *(a->data)) {
                node *nxt = b->next;
                other.erase(b);
                insert(a, b);
                b = nxt;
            } else {
                a = a->next;
            }
        }
        while (b != other.tail) {
            node *nxt = b->next;
            other.erase(b);
            insert(tail, b);
            b = nxt;
        }
    }
    /**
     * reverse the order of the elements
     * no elements are copied or moved
     */
    void reverse() {
        if (sz < 2) return;
        node *p = head;
        while (p != nullptr) {
            node *nxt = p->next;
            node *tmp = p->prev;
            p->prev = p->next;
            p->next = tmp;
            p = nxt;
        }
        node *h = head;
        head = tail;
        tail = h;
    }
    /**
     * remove all consecutive duplicate elements from the container
     * only the first element in each group of equal elements is left
     * use operator== of T to compare the elements.
     */
    void unique() {
        if (sz < 2) return;
        node *p = head->next;
        while (p != tail && p->next != tail) {
            node *nxt = p->next;
            if (*(p->data) == *(nxt->data)) {
                erase(nxt);
                delete nxt;
            } else {
                p = p->next;
            }
        }
    }
};

}

#endif //SJTU_LIST_HPP
