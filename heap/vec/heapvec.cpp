#include "heapvec.hpp"

#include <algorithm> // std::swap
#include <utility>   // std::move

namespace lasd {

    template <typename Data>
    inline unsigned long HeapVec<Data>::Parent(unsigned long i) noexcept {
        return (i == 0) ? 0 : (i - 1) / 2;
    }

    template <typename Data>
    inline unsigned long HeapVec<Data>::Left(unsigned long i) noexcept {
        return (2 * i) + 1;
    }

    template <typename Data>
    inline unsigned long HeapVec<Data>::Right(unsigned long i) noexcept {
        return (2 * i) + 2;
    }

    template <typename Data>
    void HeapVec<Data>::HeapifyDown(unsigned long i, unsigned long n) noexcept {
        while (true) {
            const unsigned long l = Left(i);
            const unsigned long r = Right(i);
            unsigned long best = i;

            if (l < n && (*this)[best] < (*this)[l]) best = l;
            if (r < n && (*this)[best] < (*this)[r]) best = r;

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
    void HeapVec<Data>::HeapifyUp(unsigned long i) noexcept {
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

    template <typename Data>
    HeapVec<Data>::HeapVec(const TraversableContainer<Data>& con)
        : Vector<Data>(con) {
        Heapify();
    }

    template <typename Data>
    HeapVec<Data>::HeapVec(MappableContainer<Data>&& con)
        : Vector<Data>(std::move(con)) {
        Heapify();
    }

    template <typename Data>
    HeapVec<Data>::HeapVec(const HeapVec& other)
        : Vector<Data>(other) {}

    template <typename Data>
    HeapVec<Data>::HeapVec(HeapVec&& other) noexcept
        : Vector<Data>(std::move(other)) {}

    template <typename Data>
    HeapVec<Data>& HeapVec<Data>::operator=(const HeapVec& other) {
        Vector<Data>::operator=(other);
        return *this;
    }

    template <typename Data>
    HeapVec<Data>& HeapVec<Data>::operator=(HeapVec&& other) noexcept {
        Vector<Data>::operator=(std::move(other));
        return *this;
    }

    template <typename Data>
    bool HeapVec<Data>::operator==(const HeapVec& other) const noexcept {
        const Vector<Data>& a = *this;
        const Vector<Data>& b = other;
        return (a == b);
    }

    template <typename Data>
    bool HeapVec<Data>::operator!=(const HeapVec& other) const noexcept {
        return !(*this == other);
    }

    template <typename Data>
    bool HeapVec<Data>::IsHeap() const noexcept {
        const unsigned long n = this->Size();
        for (unsigned long i = 1; i < n; ++i) {
            const unsigned long p = Parent(i);
            if ((*this)[p] < (*this)[i]) return false;
        }
        return true;
    }

    template <typename Data>
    void HeapVec<Data>::Heapify() noexcept {
        const unsigned long n = this->Size();
        if (n < 2) return;

        for (unsigned long i = n / 2; i > 0; --i) {
            HeapifyDown(i - 1, n);
        }
    }

    template <typename Data>
    void HeapVec<Data>::Sort() noexcept {
        Heapify();

        const unsigned long n = this->Size();
        if (n < 2) return;

        for (unsigned long end = n - 1; end > 0; --end) {
            std::swap((*this)[0], (*this)[end]);
            HeapifyDown(0, end);
        }
    }

} // namespace lasd
