#ifndef SETVEC_HPP
#define SETVEC_HPP

/* ************************************************************************** */

#include "../set.hpp"
#include "../../vector/vector.hpp"

/* ************************************************************************** */

namespace lasd {

    /* ************************************************************************** */

    template <typename Data>
    class SetVec : public virtual Set<Data>, public virtual Vector<Data> {
        // Must extend Set<Data>,
        //             Vector<Data>

    private:
        // No private data members

    protected:
        using Container::size;    // disambiguation (multiple inheritance)
        using Vector<Data>::elem; // underlying array

    public:
        // Default constructor
        SetVec() = default;

        /* ************************************************************************ */

        // Specific constructors
        SetVec(const TraversableContainer<Data>&); // A set obtained from a TraversableContainer
        SetVec(MappableContainer<Data>&&);         // A set obtained from a MappableContainer

        /* ************************************************************************ */

        // Copy constructor
        SetVec(const SetVec&);

        // Move constructor
        SetVec(SetVec&&) noexcept;

        /* ************************************************************************ */

        // Destructor
        virtual ~SetVec() = default;

        /* ************************************************************************ */

        // Copy assignment
        SetVec& operator=(const SetVec&);

        // Move assignment
        SetVec& operator=(SetVec&&) noexcept;

        /* ************************************************************************ */

        // Comparison operators
        bool operator==(const SetVec&) const noexcept;

        inline bool operator!=(const SetVec& other) const noexcept {
            return !(*this == other);
        }

        /* ************************************************************************ */

        // Specific member functions (inherited from OrderedDictionaryContainer)

        const Data& Min() const override;
        Data MinNRemove() override;
        void RemoveMin() override;

        const Data& Max() const override;
        Data MaxNRemove() override;
        void RemoveMax() override;

        const Data& Predecessor(const Data&) const override;
        Data PredecessorNRemove(const Data&) override;
        void RemovePredecessor(const Data&) override;

        const Data& Successor(const Data&) const override;
        Data SuccessorNRemove(const Data&) override;
        void RemoveSuccessor(const Data&) override;

        /* ************************************************************************ */

        // Specific member functions (inherited from DictionaryContainer)

        bool Insert(const Data&) override; // copy
        bool Insert(Data&&) override;      // move
        bool Remove(const Data&) override;

        /* ************************************************************************ */

        // Specific member functions (inherited from LinearContainer)

        const Data& operator[](const ulong) const override; // throw std::out_of_range
        const Data& Front() const override;                 // throw std::length_error when empty
        const Data& Back() const override;                  // throw std::length_error when empty

        /* ************************************************************************ */

        // Specific member function (inherited from TestableContainer)

        bool Exists(const Data&) const noexcept override;

        /* ************************************************************************ */

        // Specific member function (inherited from ClearableContainer)

        void Clear() override;

    protected:
        // Auxiliary functions (ordered-array helpers)

        // Returns the first index i such that elem[i] >= key (or size if all < key)
        ulong LowerBoundIndex(const Data&) const noexcept;

        // True if elem[idx] == key (safe only if idx < size)
        bool EqualAt(ulong idx, const Data& key) const noexcept;

        // Shift helpers (keep array sorted)
        void RemoveAt(ulong idx);              // idx < size
        void InsertAt(ulong idx, const Data&); // idx <= size
        void InsertAt(ulong idx, Data&&);      // idx <= size
    };

    /* ************************************************************************** */

} // namespace lasd

#include "setvec.cpp"

#endif // SETVEC_HPP

