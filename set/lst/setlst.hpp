#ifndef SETLST_HPP
#define SETLST_HPP

/* ************************************************************************** */

#include "../set.hpp"
#include "../../list/list.hpp"


/* ************************************************************************** */

namespace lasd {

    /* ************************************************************************** */

    template <typename Data>
    class SetLst : public virtual Set<Data>, public virtual List<Data> {
        // Must extend Set<Data>,
        //             List<Data>

    private:
        // No private data members

    protected:
        using Container::size;
        using List<Data>::head;
        using List<Data>::tail;

    public:
        // Default constructor
        SetLst() = default;

        /* ************************************************************************ */

        // Specific constructors
        SetLst(const TraversableContainer<Data>&); // A set obtained from a TraversableContainer
        SetLst(MappableContainer<Data>&&);         // A set obtained from a MappableContainer

        /* ************************************************************************ */

        // Copy constructor
        SetLst(const SetLst&);

        // Move constructor
        SetLst(SetLst&&) noexcept;

        /* ************************************************************************ */

        // Destructor
        virtual ~SetLst() = default;

        /* ************************************************************************ */

        // Copy assignment
        SetLst& operator=(const SetLst&);

        // Move assignment
        SetLst& operator=(SetLst&&) noexcept;

        /* ************************************************************************ */

        // Comparison operators
        bool operator==(const SetLst&) const noexcept;

        inline bool operator!=(const SetLst& other) const noexcept {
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

        bool Insert(const Data&) override;
        bool Insert(Data&&) override;
        bool Remove(const Data&) override;

        /* ************************************************************************ */

        // Specific member functions (inherited from LinearContainer)

        const Data& operator[](const ulong) const override;
        const Data& Front() const override;
        const Data& Back() const override;

        /* ************************************************************************ */

        // Specific member function (inherited from TestableContainer)

        bool Exists(const Data&) const noexcept override;

        /* ************************************************************************ */

        // Specific member function (inherited from ClearableContainer)

        void Clear() override;

    protected:
        // Auxiliary functions

        typename List<Data>::Node* LowerBound(const Data&) const noexcept;
        void RemoveNode(typename List<Data>::Node*) noexcept;
    };

    /* ************************************************************************** */

} // namespace lasd

#include "setlst.cpp"

#endif // SETLST_HPP
