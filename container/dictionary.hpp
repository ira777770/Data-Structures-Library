#ifndef DICTIONARY_HPP
#define DICTIONARY_HPP

/* ************************************************************************** */

#include "testable.hpp"
#include "mappable.hpp"

/* ************************************************************************** */

namespace lasd {

    /* ************************************************************************** */

    template <typename Data>
    class DictionaryContainer
        : public virtual TestableContainer<Data>,
        public virtual TraversableContainer<Data>,
        public virtual MappableContainer<Data> {
        // Must extend TestableContainer<Data>,
        //             TraversableContainer<Data>,
        //             MappableContainer<Data>

    private:
        // No private data members

    protected:
        // No protected data members

    public:
        // Destructor
        virtual ~DictionaryContainer() = default;

        /* ************************************************************************ */

        // Copy assignment
        DictionaryContainer& operator=(const DictionaryContainer& val) = delete;
        // Copy assignment of abstract types is not possible.

        // Move assignment
        DictionaryContainer& operator=(DictionaryContainer&& val) noexcept = delete;
        // Move assignment of abstract types is not possible.

        /* ************************************************************************ */

        // Comparison operators
        bool operator==(const DictionaryContainer& val) const noexcept = delete;
        // Comparison of abstract types is not possible.
        bool operator!=(const DictionaryContainer& val) const noexcept = delete;
        // Comparison of abstract types is not possible.

        /* ************************************************************************ */

        // Specific member functions

        virtual bool Insert(const Data&) = 0; // Copy of the value
        virtual bool Insert(Data&&) = 0;      // Move of the value
        virtual bool Remove(const Data&) = 0;

        bool InsertAll(const TraversableContainer<Data>&);
        // Copy of the value; From TraversableContainer; True if all are inserted

        bool InsertAll(MappableContainer<Data>&&) noexcept;
        // Move of the value; From MappableContainer; True if all are inserted

        bool RemoveAll(const TraversableContainer<Data>&);
        // From TraversableContainer; True if all are removed

        bool InsertSome(const TraversableContainer<Data>&);
        // Copy of the value; From TraversableContainer; True if some is inserted

        bool InsertSome(MappableContainer<Data>&&) noexcept;
        // Move of the value; From MappableContainer; True if some is inserted

        bool RemoveSome(const TraversableContainer<Data>&);
        // From TraversableContainer; True if some is removed

    };

    /* ************************************************************************** */

    template <typename Data>
    class OrderedDictionaryContainer : public virtual DictionaryContainer<Data> {

    private:
        // No private data members

    protected:
        // No protected data members

    public:
        // Destructor
        virtual ~OrderedDictionaryContainer() = default;

        /* ************************************************************************ */

        // Copy assignment
        OrderedDictionaryContainer& operator=(const OrderedDictionaryContainer& val) = delete;
        // Copy assignment of abstract types is not possible.

        // Move assignment
        OrderedDictionaryContainer& operator=(OrderedDictionaryContainer&& val) noexcept = delete;
        // Move assignment of abstract types is not possible.

        /* ************************************************************************ */

        // Comparison operators
        bool operator==(const OrderedDictionaryContainer& val) const noexcept = delete;
        // Comparison of abstract types is not possible.
        bool operator!=(const OrderedDictionaryContainer& val) const noexcept = delete;
        // Comparison of abstract types is not possible.

        /* ************************************************************************ */

        // Specific member functions

        virtual const Data& Min() const = 0;      // (must throw std::length_error when empty)
        virtual Data MinNRemove() = 0;            // (must throw std::length_error when empty)
        virtual void RemoveMin() = 0;             // (must throw std::length_error when empty)

        virtual const Data& Max() const = 0;      // (must throw std::length_error when empty)
        virtual Data MaxNRemove() = 0;            // (must throw std::length_error when empty)
        virtual void RemoveMax() = 0;             // (must throw std::length_error when empty)

        virtual const Data& Predecessor(const Data&) const = 0;
        // (must throw std::length_error when not found)
        virtual Data PredecessorNRemove(const Data&) = 0;
        // (must throw std::length_error when not found)
        virtual void RemovePredecessor(const Data&) = 0;
        // (must throw std::length_error when not found)

        virtual const Data& Successor(const Data&) const = 0;
        // (must throw std::length_error when not found)
        virtual Data SuccessorNRemove(const Data&) = 0;
        // (must throw std::length_error when not found)
        virtual void RemoveSuccessor(const Data&) = 0;
        // (must throw std::length_error when not found)

    };

    /* ************************************************************************** */

} // namespace lasd

#include "dictionary.cpp"

#endif // DICTIONARY_HPP