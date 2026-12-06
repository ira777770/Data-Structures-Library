#include "setvec.hpp"

#include <stdexcept>
#include <utility>

namespace lasd {

    /* ************************************************************************** */
    /* Constructors */
    /* ************************************************************************** */

    template <typename Data>
    SetVec<Data>::SetVec(const TraversableContainer<Data>& cont) {
        cont.Traverse([this](const Data& dat) { Insert(dat); });
    }

    template <typename Data>
    SetVec<Data>::SetVec(MappableContainer<Data>&& cont) {
        cont.Map([this](Data& dat) { Insert(std::move(dat)); });
    }

    template <typename Data>
    SetVec<Data>::SetVec(const SetVec& other)
        : Vector<Data>(other) {}

    template <typename Data>
    SetVec<Data>::SetVec(SetVec&& other) noexcept
        : Vector<Data>(std::move(other)) {}

    /* ************************************************************************** */
    /* Assignments */
    /* ************************************************************************** */

    template <typename Data>
    SetVec<Data>& SetVec<Data>::operator=(const SetVec& other) {
        if (this != &other) {
            Vector<Data>::operator=(other);
        }
        return *this;
    }

    template <typename Data>
    SetVec<Data>& SetVec<Data>::operator=(SetVec&& other) noexcept {
        Vector<Data>::operator=(std::move(other));
        return *this;
    }

    /* ************************************************************************** */
    /* Comparison */
    /* ************************************************************************** */

    template <typename Data>
    bool SetVec<Data>::operator==(const SetVec& other) const noexcept {
        if (size != other.size) return false;
        for (ulong i = 0; i < size; ++i) {
            if (!(elem[i] == other.elem[i])) return false;
        }
        return true;
    }

    /* ************************************************************************** */
    /* OrderedDictionaryContainer */
    /* ************************************************************************** */

    template <typename Data>
    const Data& SetVec<Data>::Min() const {
        if (size == 0) throw std::length_error("SetVec is empty");
        return elem[0];
    }

    template <typename Data>
    Data SetVec<Data>::MinNRemove() {
        if (size == 0) throw std::length_error("SetVec is empty");
        Data ret = std::move(elem[0]);
        RemoveAt(0);
        return ret;
    }

    template <typename Data>
    void SetVec<Data>::RemoveMin() {
        if (size == 0) throw std::length_error("SetVec is empty");
        RemoveAt(0);
    }

    template <typename Data>
    const Data& SetVec<Data>::Max() const {
        if (size == 0) throw std::length_error("SetVec is empty");
        return elem[size - 1];
    }

    template <typename Data>
    Data SetVec<Data>::MaxNRemove() {
        if (size == 0) throw std::length_error("SetVec is empty");
        Data ret = std::move(elem[size - 1]);
        RemoveAt(size - 1);
        return ret;
    }

    template <typename Data>
    void SetVec<Data>::RemoveMax() {
        if (size == 0) throw std::length_error("SetVec is empty");
        RemoveAt(size - 1);
    }

    template <typename Data>
    const Data& SetVec<Data>::Predecessor(const Data& key) const {
        if (size == 0) throw std::length_error("SetVec is empty");

        ulong idx = LowerBoundIndex(key);
        if (idx == 0) throw std::length_error("Predecessor not found");

        // if idx == size => all elements < key => predecessor is last
        // else predecessor is element before first >= key
        return elem[idx - 1];
    }

    template <typename Data>
    Data SetVec<Data>::PredecessorNRemove(const Data& key) {
        if (size == 0) throw std::length_error("SetVec is empty");

        ulong idx = LowerBoundIndex(key);
        if (idx == 0) throw std::length_error("Predecessor not found");

        ulong predIdx = idx - 1;
        Data ret = std::move(elem[predIdx]);
        RemoveAt(predIdx);
        return ret;
    }

    template <typename Data>
    void SetVec<Data>::RemovePredecessor(const Data& key) {
        (void)PredecessorNRemove(key);
    }

    template <typename Data>
    const Data& SetVec<Data>::Successor(const Data& key) const {
        if (size == 0) throw std::length_error("SetVec is empty");

        ulong idx = LowerBoundIndex(key);

        if (idx < size && EqualAt(idx, key)) {
            ++idx; // successor of an existing key is next element
        }

        if (idx >= size) throw std::length_error("Successor not found");
        return elem[idx];
    }

    template <typename Data>
    Data SetVec<Data>::SuccessorNRemove(const Data& key) {
        if (size == 0) throw std::length_error("SetVec is empty");

        ulong idx = LowerBoundIndex(key);

        if (idx < size && EqualAt(idx, key)) {
            ++idx;
        }

        if (idx >= size) throw std::length_error("Successor not found");

        Data ret = std::move(elem[idx]);
        RemoveAt(idx);
        return ret;
    }

    template <typename Data>
    void SetVec<Data>::RemoveSuccessor(const Data& key) {
        (void)SuccessorNRemove(key);
    }

    /* ************************************************************************** */
    /* DictionaryContainer */
    /* ************************************************************************** */

    template <typename Data>
    bool SetVec<Data>::Insert(const Data& value) {
        ulong idx = LowerBoundIndex(value);
        if (idx < size && EqualAt(idx, value)) return false;
        InsertAt(idx, value);
        return true;
    }

    template <typename Data>
    bool SetVec<Data>::Insert(Data&& value) {
        const Data& key = value;               // use before move
        ulong idx = LowerBoundIndex(key);
        if (idx < size && EqualAt(idx, key)) return false;
        InsertAt(idx, std::move(value));
        return true;
    }

    template <typename Data>
    bool SetVec<Data>::Remove(const Data& value) {
        ulong idx = LowerBoundIndex(value);
        if (idx >= size) return false;
        if (!EqualAt(idx, value)) return false;
        RemoveAt(idx);
        return true;
    }

    /* ************************************************************************** */
    /* LinearContainer */
    /* ************************************************************************** */

    template <typename Data>
    const Data& SetVec<Data>::operator[](const ulong index) const {
        if (index >= size) throw std::out_of_range("Index out of range");
        return elem[index];
    }

    template <typename Data>
    const Data& SetVec<Data>::Front() const {
        return Min();
    }

    template <typename Data>
    const Data& SetVec<Data>::Back() const {
        return Max();
    }

    /* ************************************************************************** */
    /* TestableContainer */
    /* ************************************************************************** */

    template <typename Data>
    bool SetVec<Data>::Exists(const Data& value) const noexcept {
        ulong idx = LowerBoundIndex(value);
        return (idx < size && EqualAt(idx, value));
    }

    /* ************************************************************************** */
    /* ClearableContainer */
    /* ************************************************************************** */

    template <typename Data>
    void SetVec<Data>::Clear() {
        Vector<Data>::Clear();
    }

    /* ************************************************************************** */
    /* Helpers */
    /* ************************************************************************** */

    template <typename Data>
    ulong SetVec<Data>::LowerBoundIndex(const Data& key) const noexcept {
        ulong left = 0;
        ulong right = size; // [left, right)

        while (left < right) {
            ulong mid = left + (right - left) / 2;
            if (elem[mid] < key) {
                left = mid + 1;
            }
            else {
                right = mid;
            }
        }
        return left; // first position with elem[pos] >= key (or size)
    }

    template <typename Data>
    bool SetVec<Data>::EqualAt(ulong idx, const Data& key) const noexcept {
        // equality via strict-weak-order: !(a<b) && !(b<a)
        return (!(elem[idx] < key) && !(key < elem[idx]));
    }

    template <typename Data>
    void SetVec<Data>::RemoveAt(ulong idx) {
        // idx < size is assumed by caller
        for (ulong i = idx; i + 1 < size; ++i) {
            elem[i] = std::move(elem[i + 1]);
        }

        if (size == 1) {
            Vector<Data>::Clear();
        }
        else {
            Vector<Data>::Resize(size - 1);
        }
    }

    template <typename Data>
    void SetVec<Data>::InsertAt(ulong idx, const Data& value) {
        const ulong oldSize = size;
        Vector<Data>::Resize(oldSize + 1);

        for (ulong i = oldSize; i > idx; --i) {
            elem[i] = std::move(elem[i - 1]);
        }
        elem[idx] = value;
    }

    template <typename Data>
    void SetVec<Data>::InsertAt(ulong idx, Data&& value) {
        const ulong oldSize = size;
        Vector<Data>::Resize(oldSize + 1);

        for (ulong i = oldSize; i > idx; --i) {
            elem[i] = std::move(elem[i - 1]);
        }
        elem[idx] = std::move(value);
    }

    /* ************************************************************************** */

} // namespace lasd
