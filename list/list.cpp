#include "list.hpp"

#include <stdexcept>
#include <utility>

namespace lasd {

    /* ************************************************************************** */
    /* Node */
    /* ************************************************************************** */

    template <typename Data>
    List<Data>::Node::Node(const Data& data) : element(data) {}

    template <typename Data>
    List<Data>::Node::Node(Data&& data) noexcept : element(std::move(data)) {}

    template <typename Data>
    List<Data>::Node::Node(const Node& node) : element(node.element), next(nullptr), prev(nullptr) {}

    template <typename Data>
    List<Data>::Node::Node(Node&& node) noexcept
        : element(std::move(node.element)), next(node.next), prev(node.prev) {
        node.next = nullptr;
        node.prev = nullptr;
    }

    template <typename Data>
    bool List<Data>::Node::operator==(const Node& other) const noexcept {
        return element == other.element;
    }

    template <typename Data>
    bool List<Data>::Node::operator!=(const Node& other) const noexcept {
        return !(*this == other);
    }

    template <typename Data>
    typename List<Data>::Node* List<Data>::Node::Clone() const {
        return new Node(*this);
    }

    /* ************************************************************************** */
    /* Constructors */
    /* ************************************************************************** */

    template <typename Data>
    List<Data>::List(const TraversableContainer<Data>& cont) {
        cont.Traverse([this](const Data& dat) { InsertAtBack(dat); });
    }

    template <typename Data>
    List<Data>::List(MappableContainer<Data>&& cont) {
        cont.Map([this](Data& dat) { InsertAtBack(std::move(dat)); });
    }

    template <typename Data>
    List<Data>::List(const List& other) {
        for (Node* cur = other.head; cur != nullptr; cur = cur->next) {
            InsertAtBack(cur->element);
        }
    }

    template <typename Data>
    List<Data>::List(List&& other) noexcept {
        std::swap(head, other.head);
        std::swap(tail, other.tail);
        std::swap(size, other.size);
    }

    template <typename Data>
    List<Data>::~List() {
        Clear();
    }

    /* ************************************************************************** */
    /* Assignments */
    /* ************************************************************************** */

    template <typename Data>
    List<Data>& List<Data>::operator=(const List& other) {
        if (this != &other) {
            List<Data> tmp(other);
            std::swap(head, tmp.head);
            std::swap(tail, tmp.tail);
            std::swap(size, tmp.size);
        }
        return *this;
    }

    template <typename Data>
    List<Data>& List<Data>::operator=(List&& other) noexcept {
        std::swap(head, other.head);
        std::swap(tail, other.tail);
        std::swap(size, other.size);
        return *this;
    }

    /* ************************************************************************** */
    /* Comparison */
    /* ************************************************************************** */

    template <typename Data>
    bool List<Data>::operator==(const List& other) const noexcept {
        if (size != other.size) return false;

        Node* a = head;
        Node* b = other.head;

        while (a != nullptr && b != nullptr) {
            if (a->element != b->element) return false;
            a = a->next;
            b = b->next;
        }

        return (a == nullptr && b == nullptr);
    }

    template <typename Data>
    bool List<Data>::operator!=(const List& other) const noexcept {
        return !(*this == other);
    }

    /* ************************************************************************** */
    /* List operations */
    /* ************************************************************************** */

    template <typename Data>
    void List<Data>::InsertAtFront(const Data& val) {
        Node* n = new Node(val);

        n->next = head;
        n->prev = nullptr;

        if (head != nullptr) {
            head->prev = n;
        }
        else {
            tail = n;
        }

        head = n;
        ++size;
    }

    template <typename Data>
    void List<Data>::InsertAtFront(Data&& val) {
        Node* n = new Node(std::move(val));

        n->next = head;
        n->prev = nullptr;

        if (head != nullptr) {
            head->prev = n;
        }
        else {
            tail = n;
        }

        head = n;
        ++size;
    }

    template <typename Data>
    void List<Data>::InsertAtBack(const Data& val) {
        Node* n = new Node(val);

        n->prev = tail;
        n->next = nullptr;

        if (tail != nullptr) {
            tail->next = n;
        }
        else {
            head = n;
        }

        tail = n;
        ++size;
    }

    template <typename Data>
    void List<Data>::InsertAtBack(Data&& val) {
        Node* n = new Node(std::move(val));

        n->prev = tail;
        n->next = nullptr;

        if (tail != nullptr) {
            tail->next = n;
        }
        else {
            head = n;
        }

        tail = n;
        ++size;
    }

    template <typename Data>
    void List<Data>::RemoveFromFront() {
        if (size == 0) throw std::length_error("List is empty");

        Node* tmp = head;
        head = head->next;

        if (head != nullptr) {
            head->prev = nullptr;
        }
        else {
            tail = nullptr;
        }

        delete tmp;
        --size;
    }

    template <typename Data>
    Data List<Data>::FrontNRemove() {
        if (size == 0) throw std::length_error("List is empty");

        Data ret = std::move(head->element);
        RemoveFromFront();
        return ret;
    }

    template <typename Data>
    void List<Data>::RemoveFromBack() {
        if (size == 0) throw std::length_error("List is empty");

        Node* tmp = tail;
        tail = tail->prev;

        if (tail != nullptr) {
            tail->next = nullptr;
        }
        else {
            head = nullptr;
        }

        delete tmp;
        --size;
    }

    template <typename Data>
    Data List<Data>::BackNRemove() {
        if (size == 0) throw std::length_error("List is empty");

        Data ret = std::move(tail->element);
        RemoveFromBack();
        return ret;
    }

    /* ************************************************************************** */
    /* Indexing + Front/Back */
    /* ************************************************************************** */

    template <typename Data>
    typename List<Data>::Node* List<Data>::NodeAt(ulong index) const {
        if (index < size / 2) {
            Node* cur = head;
            while (index-- > 0) cur = cur->next;
            return cur;
        }
        else {
            ulong steps = (size - 1) - index;
            Node* cur = tail;
            while (steps-- > 0) cur = cur->prev;
            return cur;
        }
    }

    template <typename Data>
    Data& List<Data>::operator[](const ulong index) {
        if (index >= size) throw std::out_of_range("Index out of range");
        return NodeAt(index)->element;
    }

    template <typename Data>
    const Data& List<Data>::operator[](const ulong index) const {
        if (index >= size) throw std::out_of_range("Index out of range");
        return NodeAt(index)->element;
    }

    template <typename Data>
    Data& List<Data>::Front() {
        if (size == 0) throw std::length_error("List is empty");
        return head->element;
    }

    template <typename Data>
    const Data& List<Data>::Front() const {
        if (size == 0) throw std::length_error("List is empty");
        return head->element;
    }

    template <typename Data>
    Data& List<Data>::Back() {
        if (size == 0) throw std::length_error("List is empty");
        return tail->element;
    }

    template <typename Data>
    const Data& List<Data>::Back() const {
        if (size == 0) throw std::length_error("List is empty");
        return tail->element;
    }

    /* ************************************************************************** */
    /* Clear */
    /* ************************************************************************** */

    template <typename Data>
    void List<Data>::Clear() {
        Node* cur = head;
        while (cur != nullptr) {
            Node* nxt = cur->next;
            delete cur;
            cur = nxt;
        }
        head = tail = nullptr;
        size = 0;
    }

    /* ************************************************************************** */
    /* Traversal */
    /* ************************************************************************** */

    template <typename Data>
    void List<Data>::Traverse(TraverseFun fun) const {
        PreOrderTraverse(fun);
    }

    template <typename Data>
    void List<Data>::PreOrderTraverse(TraverseFun fun) const {
        PreOrderTraverse(fun, head);
    }

    template <typename Data>
    void List<Data>::PostOrderTraverse(TraverseFun fun) const {
        // reverse order for linear container
        const Node* cur = tail;
        while (cur != nullptr) {
            fun(cur->element);
            cur = cur->prev;
        }
    }

    template <typename Data>
    void List<Data>::PreOrderTraverse(TraverseFun fun, const Node* node) {
        const Node* cur = node;
        while (cur != nullptr) {
            fun(cur->element);
            cur = cur->next;
        }
    }

    /* ************************************************************************** */
    /* Map */
    /* ************************************************************************** */

    template <typename Data>
    void List<Data>::Map(MapFun fun) {
        PreOrderMap(fun);
    }

    template <typename Data>
    void List<Data>::PreOrderMap(MapFun fun) {
        PreOrderMap(fun, head);
    }

    template <typename Data>
    void List<Data>::PostOrderMap(MapFun fun) {
        Node* cur = tail;
        while (cur != nullptr) {
            fun(cur->element);
            cur = cur->prev;
        }
    }

    template <typename Data>
    void List<Data>::PreOrderMap(MapFun fun, Node* node) {
        Node* cur = node;
        while (cur != nullptr) {
            fun(cur->element);
            cur = cur->next;
        }
    }

    /* ************************************************************************** */

} // namespace lasd

