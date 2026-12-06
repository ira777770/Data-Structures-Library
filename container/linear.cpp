#include "linear.hpp"

#include <stdexcept>
#include <utility>

namespace lasd {

    /* ************************************************************************** */
    /* LINEAR CONTAINER */
    /* ************************************************************************** */

    template <typename Data>
    bool LinearContainer<Data>::operator==(const LinearContainer& val) const {
        const ulong n = this->Size();
        if (n != val.Size()) {
            return false;
        }

        for (ulong i = 0; i < n; ++i) {
            if (!((*this)[i] == val[i])) {
                return false;
            }
        }

        return true;
    }

    template <typename Data>
    bool LinearContainer<Data>::operator!=(const LinearContainer& val) const {
        return !(*this == val);
    }

    template <typename Data>
    const Data& LinearContainer<Data>::Front() const {
        if (this->Empty()) {
            throw std::length_error("Empty container");
        }
        return (*this)[0];
    }

    template <typename Data>
    const Data& LinearContainer<Data>::Back() const {
        if (this->Empty()) {
            throw std::length_error("Empty container");
        }
        return (*this)[this->Size() - 1];
    }

    template <typename Data>
    void LinearContainer<Data>::Traverse(TraverseFun fun) const {
        PreOrderTraverse(fun);
    }

    template <typename Data>
    void LinearContainer<Data>::PreOrderTraverse(TraverseFun fun) const {
        const ulong n = this->Size();
        for (ulong i = 0; i < n; ++i) {
            fun((*this)[i]);
        }
    }

    template <typename Data>
    void LinearContainer<Data>::PostOrderTraverse(TraverseFun fun) const {
        for (ulong i = this->Size(); i > 0; --i) {
            fun((*this)[i - 1]);
        }
    }

    /* ************************************************************************** */
    /* MUTABLE LINEAR CONTAINER */
    /* ************************************************************************** */

    template <typename Data>
    Data& MutableLinearContainer<Data>::Front() {
        if (this->Empty()) {
            throw std::length_error("Empty container");
        }
        return (*this)[0];
    }

    template <typename Data>
    Data& MutableLinearContainer<Data>::Back() {
        if (this->Empty()) {
            throw std::length_error("Empty container");
        }
        return (*this)[this->Size() - 1];
    }

    template <typename Data>
    void MutableLinearContainer<Data>::Map(MapFun fun) {
        PreOrderMap(fun);
    }

    template <typename Data>
    void MutableLinearContainer<Data>::PreOrderMap(MapFun fun) {
        const ulong n = this->Size();
        for (ulong i = 0; i < n; ++i) {
            fun((*this)[i]);
        }
    }

    template <typename Data>
    void MutableLinearContainer<Data>::PostOrderMap(MapFun fun) {
        for (ulong i = this->Size(); i > 0; --i) {
            fun((*this)[i - 1]);
        }
    }

    /* ************************************************************************** */
    /* SORTABLE LINEAR CONTAINER */
    /* ************************************************************************** */

    template <typename Data>
    void SortableLinearContainer<Data>::Sort() noexcept {
        if (!this->Empty()) {
            QuickSort(0, this->Size() - 1);
        }
    }

    template <typename Data>
    void SortableLinearContainer<Data>::QuickSort(ulong p, ulong r) noexcept {
        if (p < r) {
            const ulong q = Partition(p, r);
            QuickSort(p, q);
            QuickSort(q + 1, r);
        }
    }

    template <typename Data>
    ulong SortableLinearContainer<Data>::Partition(ulong p, ulong r) noexcept {
        Data pivot = (*this)[p];

        // IMPORTANT: avoid unsigned underflow when p == 0
        long i = static_cast<long>(p) - 1;
        long j = static_cast<long>(r) + 1;

        while (true) {
            do {
                --j;
            } while (pivot < (*this)[static_cast<ulong>(j)]);

            do {
                ++i;
            } while (pivot > (*this)[static_cast<ulong>(i)]);

            if (i < j) {
                std::swap((*this)[static_cast<ulong>(i)], (*this)[static_cast<ulong>(j)]);
            }
            else {
                return static_cast<ulong>(j);
            }
        }
    }

    /* ************************************************************************** */

} // namespace lasd