#ifndef PQHEAP_HPP
#define PQHEAP_HPP

/* ************************************************************************** */

#include "../pq.hpp"
#include "../../heap/vec/heapvec.hpp"

#include <utility>   // std::move
#include <stdexcept> // std::length_error, std::out_of_range

/* ************************************************************************** */

namespace lasd {

    /* ************************************************************************** */

    template <typename Data>
    class PQHeap : public virtual PQ<Data>,
        protected HeapVec<Data> {
        // Must extend PQ<Data>,
        // Could extend HeapVec<Data>

    private:
        // Index helpers
        static unsigned long Parent(unsigned long i) noexcept { return (i == 0) ? 0 : (i - 1) / 2; }
        static unsigned long Left(unsigned long i) noexcept { return (2 * i) + 1; }
        static unsigned long Right(unsigned long i) noexcept { return (2 * i) + 2; }

        // Heap restoration helpers
        void SiftDown(unsigned long i, unsigned long n) noexcept;
        void SiftUp(unsigned long i) noexcept;

    public:
        // Re-expose HeapVec interface publicly (because HeapVec is inherited protected)
        using HeapVec<Data>::operator[];
        using HeapVec<Data>::Front;
        using HeapVec<Data>::Back;
        using HeapVec<Data>::Size;
        using HeapVec<Data>::Empty;
        using HeapVec<Data>::Clear;  
        using HeapVec<Data>::Resize;

        using HeapVec<Data>::Traverse;
        using HeapVec<Data>::Map;
        //using HeapVec<Data>::template Fold;

        /* ************************************************************************ */

        // Default constructor
        PQHeap() = default;

        // Specific constructors
        PQHeap(const TraversableContainer<Data>&); // from TraversableContainer
        PQHeap(MappableContainer<Data>&&);         // from MappableContainer

        // Copy / move constructors
        PQHeap(const PQHeap&);
        PQHeap(PQHeap&&) noexcept;

        // Destructor
        ~PQHeap() override = default;

        /* ************************************************************************ */

        // Copy / move assignment
        PQHeap& operator=(const PQHeap&);
        PQHeap& operator=(PQHeap&&) noexcept;

        /* ************************************************************************ */

        // Comparison operators (структурна рівність як у HeapVec/Vector)
        bool operator==(const PQHeap&) const noexcept;
        bool operator!=(const PQHeap&) const noexcept;

        /* ************************************************************************ */

        // ClearableContainer
        void Clear() override;

        /* ************************************************************************ */

        // PQ interface
        const Data& Tip() const override;     // throw std::length_error when empty
        void RemoveTip() override;            // throw std::length_error when empty
        Data TipNRemove() override;           // throw std::length_error when empty

        void Insert(const Data&) override;    // copy
        void Insert(Data&&) override;         // move

      
        void Change(const ulong, const Data&) override; // throw std::out_of_range if index invalid
        void Change(const ulong, Data&&) override;      // throw std::out_of_range if index invalid
    };

    /* ************************************************************************** */

} // namespace lasd

#include "pqheap.cpp"

#endif // PQHEAP_HPP
