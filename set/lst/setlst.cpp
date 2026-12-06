#include "setlst.hpp"

#include <stdexcept>
#include <utility>

namespace lasd {

    /* ************************************************************************** */
    /* Constructors */
    /* ************************************************************************** */

    template <typename Data>
    SetLst<Data>::SetLst(const TraversableContainer<Data>& cont) {
        cont.Traverse([this](const Data& dat) { Insert(dat); });
    }

    template <typename Data>
    SetLst<Data>::SetLst(MappableContainer<Data>&& cont) {
        cont.Map([this](Data& dat) { Insert(std::move(dat)); });
    }

    template <typename Data>
    SetLst<Data>::SetLst(const SetLst& other) : List<Data>(other) {}

    template <typename Data>
    SetLst<Data>::SetLst(SetLst&& other) noexcept : List<Data>(std::move(other)) {}

    /* ************************************************************************** */
    /* Assignments */
    /* ************************************************************************** */

    template <typename Data>
    SetLst<Data>& SetLst<Data>::operator=(const SetLst& other) {
        if (this != &other) {
            List<Data>::operator=(other);
        }
        return *this;
    }

    template <typename Data>
    SetLst<Data>& SetLst<Data>::operator=(SetLst&& other) noexcept {
        List<Data>::operator=(std::move(other));
        return *this;
    }

    /* ************************************************************************** */
    /* Comparison */
    /* ************************************************************************** */

    template <typename Data>
    bool SetLst<Data>::operator==(const SetLst& other) const noexcept {
        return List<Data>::operator==(other);
    }

    /* ************************************************************************** */
    /* OrderedDictionaryContainer */
    /* ************************************************************************** */

    template <typename Data>
    const Data& SetLst<Data>::Min() const {
        if (size == 0) {
            throw std::length_error("SetLst is empty");
        }
        return head->element;
    }

    template <typename Data>
    Data SetLst<Data>::MinNRemove() {
        if (size == 0) {
            throw std::length_error("SetLst is empty");
        }
        Data ret = std::move(head->element);
        List<Data>::RemoveFromFront();
        return ret;
    }

    template <typename Data>
    void SetLst<Data>::RemoveMin() {
        if (size == 0) {
            throw std::length_error("SetLst is empty");
        }
        List<Data>::RemoveFromFront();
    }

    template <typename Data>
    const Data& SetLst<Data>::Max() const {
        if (size == 0) {
            throw std::length_error("SetLst is empty");
        }
        return tail->element;
    }

    template <typename Data>
    Data SetLst<Data>::MaxNRemove() {
        if (size == 0) {
            throw std::length_error("SetLst is empty");
        }
        Data ret = std::move(tail->element);
        List<Data>::RemoveFromBack();
        return ret;
    }

    template <typename Data>
    void SetLst<Data>::RemoveMax() {
        if (size == 0) {
            throw std::length_error("SetLst is empty");
        }
        List<Data>::RemoveFromBack();
    }

    template <typename Data>
    const Data& SetLst<Data>::Predecessor(const Data& key) const {
        if (size == 0) {
            throw std::length_error("SetLst is empty");
        }

        auto* lb = LowerBound(key);

        typename List<Data>::Node* pred = nullptr;

        if (lb == nullptr) {
            // all elements < key
            pred = tail;
        }
        else {
            // lb is first >= key, predecessor is previous of lb
            pred = lb->prev;
        }

        if (pred == nullptr) {
            throw std::length_error("Predecessor not found");
        }

        return pred->element;
    }

    template <typename Data>
    Data SetLst<Data>::PredecessorNRemove(const Data& key) {
        if (size == 0) {
            throw std::length_error("SetLst is empty");
        }

        auto* lb = LowerBound(key);
        typename List<Data>::Node* pred = nullptr;

        if (lb == nullptr) {
            pred = tail;
        }
        else {
            pred = lb->prev;
        }

        if (pred == nullptr) {
            throw std::length_error("Predecessor not found");
        }

        Data ret = std::move(pred->element);
        RemoveNode(pred);
        return ret;
    }

    template <typename Data>
    void SetLst<Data>::RemovePredecessor(const Data& key) {
        (void)PredecessorNRemove(key);
    }

    template <typename Data>
    const Data& SetLst<Data>::Successor(const Data& key) const {
        if (size == 0) {
            throw std::length_error("SetLst is empty");
        }

        auto* lb = LowerBound(key);

        if (lb != nullptr && !(key < lb->element) && !(lb->element < key)) {
            // lb == key, successor is next
            lb = lb->next;
        }

        if (lb == nullptr) {
            throw std::length_error("Successor not found");
        }

        return lb->element;
    }

    template <typename Data>
    Data SetLst<Data>::SuccessorNRemove(const Data& key) {
        if (size == 0) {
            throw std::length_error("SetLst is empty");
        }

        auto* lb = LowerBound(key);

        if (lb != nullptr && !(key < lb->element) && !(lb->element < key)) {
            lb = lb->next;
        }

        if (lb == nullptr) {
            throw std::length_error("Successor not found");
        }

        Data ret = std::move(lb->element);
        RemoveNode(lb);
        return ret;
    }

    template <typename Data>
    void SetLst<Data>::RemoveSuccessor(const Data& key) {
        (void)SuccessorNRemove(key);
    }

    /* ************************************************************************** */
    /* DictionaryContainer */
    /* ************************************************************************** */

    template <typename Data>
    bool SetLst<Data>::Insert(const Data& value) {
        auto* pos = LowerBound(value);

        if (pos != nullptr && !(value < pos->element) && !(pos->element < value)) {
            return false; // already present
        }

        auto* node = new typename List<Data>::Node(value);

        if (pos == nullptr) {
            // insert at end
            node->prev = tail;
            node->next = nullptr;
            if (tail != nullptr) tail->next = node;
            else head = node; // was empty
            tail = node;
        }
        else {
            // insert before pos
            node->next = pos;
            node->prev = pos->prev;

            if (pos->prev != nullptr) pos->prev->next = node;
            else head = node; // inserting at front

            pos->prev = node;
        }

        ++size;
        return true;
    }

    template <typename Data>
    bool SetLst<Data>::Insert(Data&& value) {
        auto* pos = LowerBound(value);

        if (pos != nullptr && !(value < pos->element) && !(pos->element < value)) {
            return false; // already present
        }

        auto* node = new typename List<Data>::Node(std::move(value));

        if (pos == nullptr) {
            node->prev = tail;
            node->next = nullptr;
            if (tail != nullptr) tail->next = node;
            else head = node;
            tail = node;
        }
        else {
            node->next = pos;
            node->prev = pos->prev;

            if (pos->prev != nullptr) pos->prev->next = node;
            else head = node;

            pos->prev = node;
        }

        ++size;
        return true;
    }

    template <typename Data>
    bool SetLst<Data>::Remove(const Data& value) {
        auto* pos = LowerBound(value);

        if (pos == nullptr) return false;
        if (value < pos->element || pos->element < value) return false;

        RemoveNode(pos);
        return true;
    }

    /* ************************************************************************** */
    /* LinearContainer */
    /* ************************************************************************** */

    template <typename Data>
    const Data& SetLst<Data>::operator[](const ulong index) const {
        return List<Data>::operator[](index);
    }

    template <typename Data>
    const Data& SetLst<Data>::Front() const {
        return Min();
    }

    template <typename Data>
    const Data& SetLst<Data>::Back() const {
        return Max();
    }

    /* ************************************************************************** */
    /* TestableContainer */
    /* ************************************************************************** */

    template <typename Data>
    bool SetLst<Data>::Exists(const Data& value) const noexcept {
        // exploit ordering: stop when current >= value
        auto* cur = head;
        while (cur != nullptr && cur->element < value) {
            cur = cur->next;
        }
        return (cur != nullptr && !(value < cur->element) && !(cur->element < value));
    }

    /* ************************************************************************** */
    /* ClearableContainer */
    /* ************************************************************************** */

    template <typename Data>
    void SetLst<Data>::Clear() {
        List<Data>::Clear();
    }

    /* ************************************************************************** */
    /* Helpers */
    /* ************************************************************************** */

    template <typename Data>
    typename List<Data>::Node* SetLst<Data>::LowerBound(const Data& key) const noexcept {
        auto* cur = head;
        while (cur != nullptr && cur->element < key) {
            cur = cur->next;
        }
        return cur; // first >= key (or nullptr)
    }

    template <typename Data>
    void SetLst<Data>::RemoveNode(typename List<Data>::Node* node) noexcept {
        if (node == nullptr) return;

        if (node->prev != nullptr) node->prev->next = node->next;
        else head = node->next;

        if (node->next != nullptr) node->next->prev = node->prev;
        else tail = node->prev;

        delete node;
        --size;
    }

    /* ************************************************************************** */

} // namespace lasd
