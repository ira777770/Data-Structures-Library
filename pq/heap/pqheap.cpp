#include "pqheap.hpp"

#include <algorithm>  // std::swap
#include <stdexcept>  // std::length_error, std::out_of_range
#include <utility>    // std::move

namespace lasd {

    /* ************************************************************************** */
    /* Heap restore helpers                                                       */
    /* ************************************************************************** */

    template <typename Data>
    void PQHeap<Data>::SiftDown(unsigned long i, unsigned long n) noexcept {
        while (true) {
            const unsigned long l = Left(i);
            const unsigned long r = Right(i);
            unsigned long best = i;

            if (l < n && ((*this)[best] < (*this)[l])) best = l;
            if (r < n && ((*this)[best] < (*this)[r])) best = r;

            if (best != i) {
                std::swap((*this)[i], (*this)[best]);
                i = best;
            }
            else {
                break;
            }
        }
    }

    template <typename Data>
    void PQHeap<Data>::SiftUp(unsigned long i) noexcept {
        while (i > 0) {
            const unsigned long p = Parent(i);
            if ((*this)[p] < (*this)[i]) {
                std::swap((*this)[p], (*this)[i]);
                i = p;
            }
            else {
                break;
            }
        }
    }

    /* ************************************************************************** */
    /* Constructors                                                               */
    /* ************************************************************************** */

    template <typename Data>
    PQHeap<Data>::PQHeap(const TraversableContainer<Data>& con)
        : HeapVec<Data>(con) {}

    template <typename Data>
    PQHeap<Data>::PQHeap(MappableContainer<Data>&& con)
        : HeapVec<Data>(std::move(con)) {}

    template <typename Data>
    PQHeap<Data>::PQHeap(const PQHeap& other)
        : HeapVec<Data>(static_cast<const HeapVec<Data>&>(other)) {}

    template <typename Data>
    PQHeap<Data>::PQHeap(PQHeap&& other) noexcept
        : HeapVec<Data>(std::move(static_cast<HeapVec<Data>&>(other))) {}

    /* ************************************************************************** */
    /* Assignments                                                                */
    /* ************************************************************************** */

    template <typename Data>
    PQHeap<Data>& PQHeap<Data>::operator=(const PQHeap& other) {
        if (this != &other) {
            HeapVec<Data>::operator=(static_cast<const HeapVec<Data>&>(other));
        }
        return *this;
    }

    template <typename Data>
    PQHeap<Data>& PQHeap<Data>::operator=(PQHeap&& other) noexcept {
        if (this != &other) {
            HeapVec<Data>::operator=(std::move(static_cast<HeapVec<Data>&>(other)));
        }
        return *this;
    }

    /* ************************************************************************** */
    /* Comparisons                                                                */
    /* ************************************************************************** */

    template <typename Data>
    bool PQHeap<Data>::operator==(const PQHeap& other) const noexcept {
        return static_cast<const HeapVec<Data>&>(*this) ==
            static_cast<const HeapVec<Data>&>(other);
    }

    template <typename Data>
    bool PQHeap<Data>::operator!=(const PQHeap& other) const noexcept {
        return !(*this == other);
    }

    /* ************************************************************************** */
    /* ClearableContainer                                                         */
    /* ************************************************************************** */

    template <typename Data>
    void PQHeap<Data>::Clear() {
        HeapVec<Data>::Clear();
    }

    /* ************************************************************************** */
    /* PQ interface                                                               */
    /* ************************************************************************** */

    template <typename Data>
    const Data& PQHeap<Data>::Tip() const {
        if (this->Empty()) {
            throw std::length_error("Priority queue is empty");
        }
        return (*this)[0];
    }

    template <typename Data>
    void PQHeap<Data>::RemoveTip() {
        if (this->Empty()) {
            throw std::length_error("Priority queue is empty");
        }

        const unsigned long n = this->Size();
        if (n == 1) {
            HeapVec<Data>::Clear();
            return;
        }

        std::swap((*this)[0], (*this)[n - 1]);
        HeapVec<Data>::Resize(n - 1);
        SiftDown(0, n - 1);
    }

    template <typename Data>
    Data PQHeap<Data>::TipNRemove() {
        if (this->Empty()) {
            throw std::length_error("Priority queue is empty");
        }
        Data ret = std::move((*this)[0]);
        RemoveTip();
        return ret;
    }

    template <typename Data>
    void PQHeap<Data>::Insert(const Data& val) {
        const unsigned long n = this->Size();
        HeapVec<Data>::Resize(n + 1);
        (*this)[n] = val;
        SiftUp(n);
    }

    template <typename Data>
    void PQHeap<Data>::Insert(Data&& val) {
        const unsigned long n = this->Size();
        HeapVec<Data>::Resize(n + 1);
        (*this)[n] = std::move(val);
        SiftUp(n);
    }

    
    template <typename Data>
    void PQHeap<Data>::Change(const unsigned long i, const Data& val) {
        if (this->Empty()) {
            throw std::length_error("Priority queue is empty");
        }
        if (i >= this->Size()) {
            throw std::out_of_range("Index out of range");
        }

        (*this)[i] = val;

        
        if (i > 0) {
            const unsigned long p = Parent(i);
            if ((*this)[p] < (*this)[i]) {
                SiftUp(i);
                return;
            }
        }
        SiftDown(i, this->Size());
    }

    template <typename Data>
    void PQHeap<Data>::Change(const unsigned long i, Data&& val) {
        if (this->Empty()) {
            throw std::length_error("Priority queue is empty");
        }
        if (i >= this->Size()) {
            throw std::out_of_range("Index out of range");
        }

        (*this)[i] = std::move(val);

        if (i > 0) {
            const unsigned long p = Parent(i);
            if ((*this)[p] < (*this)[i]) {
                SiftUp(i);
                return;
            }
        }
        SiftDown(i, this->Size());
    }

    /* ************************************************************************** */

} // namespace lasd
