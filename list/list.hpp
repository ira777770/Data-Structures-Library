#ifndef LIST_HPP
#define LIST_HPP

/* ************************************************************************** */

#include <utility>

#include "../container/container.hpp"
#include "../container/linear.hpp"

/* ************************************************************************** */

namespace lasd {

    /* ************************************************************************** */

    template <typename Data>
    class List : public virtual ClearableContainer,
        public virtual MutableLinearContainer<Data> {
        // Must extend ClearableContainer,
        //             MutableLinearContainer<Data>

    private:
        // No private data members

    protected:
        using Container::size;

        struct Node {

            Data element;
            Node* next = nullptr; // forward
            Node* prev = nullptr; // backward

            /* ********************************************************************** */
            // Default constructor
            Node() = default;

            /* ********************************************************************** */
            // Specific constructors
            Node(const Data&);
            Node(Data&&) noexcept;

            /* ********************************************************************** */
            // Copy constructor (copies ONLY the value, not the chain)
            Node(const Node&);

            // Move constructor
            Node(Node&&) noexcept;

            /* ********************************************************************** */
            // Destructor
            ~Node() = default;

            /* ********************************************************************** */
            // Comparison operators
            bool operator==(const Node&) const noexcept;
            bool operator!=(const Node&) const noexcept;

            /* ********************************************************************** */
            // Specific member functions
            Node* Clone() const;
        };

        Node* head = nullptr;
        Node* tail = nullptr;

    public:
        // Default constructor
        List() = default;

        /* ************************************************************************ */

        // Specific constructors
        List(const TraversableContainer<Data>&); // A list obtained from a TraversableContainer
        List(MappableContainer<Data>&&);         // A list obtained from a MappableContainer

        /* ************************************************************************ */

        // Copy constructor
        List(const List&);

        // Move constructor
        List(List&&) noexcept;

        /* ************************************************************************ */

        // Destructor
        virtual ~List();

        /* ************************************************************************ */

        // Copy assignment
        List& operator=(const List&);

        // Move assignment
        List& operator=(List&&) noexcept;

        /* ************************************************************************ */

        // Comparison operators
        bool operator==(const List&) const noexcept;
        bool operator!=(const List&) const noexcept;

        /* ************************************************************************ */

        // Specific member functions

        void InsertAtFront(const Data&); // Copy of the value
        void InsertAtFront(Data&&);      // Move of the value
        void RemoveFromFront();          // (must throw std::length_error when empty)
        Data FrontNRemove();             // (must throw std::length_error when empty)

        void InsertAtBack(const Data&);  // Copy of the value
        void InsertAtBack(Data&&);       // Move of the value
        void RemoveFromBack();           // (must throw std::length_error when empty)
        Data BackNRemove();              // (must throw std::length_error when empty)

        /* ************************************************************************ */

        // Specific member functions (inherited from MutableLinearContainer)

        Data& operator[](const ulong) override; // throw std::out_of_range
        Data& Front() override;                 // throw std::length_error when empty
        Data& Back() override;                  // throw std::length_error when empty

        /* ************************************************************************ */

        // Specific member functions (inherited from LinearContainer)

        const Data& operator[](const ulong) const override; // throw std::out_of_range
        const Data& Front() const override;                 // throw std::length_error when empty
        const Data& Back() const override;                  // throw std::length_error when empty

        /* ************************************************************************ */

        // Specific member function (inherited from MappableContainer)

        using typename MappableContainer<Data>::MapFun;

        void Map(MapFun) override;
        void PreOrderMap(MapFun) override;
        void PostOrderMap(MapFun) override;

        /* ************************************************************************ */

        // Specific member function (inherited from TraversableContainer)

        using typename TraversableContainer<Data>::TraverseFun;

        void Traverse(TraverseFun) const override;
        void PreOrderTraverse(TraverseFun) const override;
        void PostOrderTraverse(TraverseFun) const override;

        /* ************************************************************************ */

        // Specific member function (inherited from ClearableContainer)

        void Clear() override;

    protected:
        // Auxiliary member functions
        Node* NodeAt(ulong) const;

        static void PreOrderTraverse(TraverseFun, const Node*);
        static void PreOrderMap(MapFun, Node*);

    };

    /* ************************************************************************** */

} // namespace lasd

#include "list.cpp"

#endif // LIST_HPP