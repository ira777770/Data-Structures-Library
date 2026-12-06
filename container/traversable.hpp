#ifndef TRAVERSABLE_HPP
#define TRAVERSABLE_HPP

/* ************************************************************************** */

#include <functional>

/* ************************************************************************** */

#include "testable.hpp"

/* ************************************************************************** */

namespace lasd {

    /* ************************************************************************** */

    template <typename Data>
    class TraversableContainer : public virtual TestableContainer<Data> {
        // Must extend TestableContainer<Data>

    private:
        // No private data members

    protected:
        // No protected data members

    public:
        // Destructor
        virtual ~TraversableContainer() = default;

        /* ************************************************************************ */

        // Copy assignment
        TraversableContainer& operator=(const TraversableContainer&) = delete;
        // Copy assignment of abstract types is not possible.

        // Move assignment
        TraversableContainer& operator=(TraversableContainer&&) noexcept = delete;
        // Move assignment of abstract types is not possible.

        /* ************************************************************************ */

        // Comparison operators
        bool operator==(const TraversableContainer&) const noexcept = delete;
        bool operator!=(const TraversableContainer&) const noexcept = delete;
        // Comparison of abstract types might be possible.

        /* ************************************************************************ */

        // Specific member function

        // do NOT self-reference TraversableContainer<Data>::TraverseFun
        using TraverseFun = std::function<void(const Data&)>;

        virtual void Traverse(TraverseFun) const = 0;

        template <typename Accumulator>
        using FoldFun = std::function<Accumulator(const Data&, const Accumulator&)>;

        template <typename Accumulator>
        inline Accumulator Fold(FoldFun<Accumulator>, Accumulator) const;

        /* ************************************************************************ */

        // Specific member function (inherited from TestableContainer)

        inline bool Exists(const Data&) const noexcept override;

    };

    /* ************************************************************************** */

    template <typename Data>
    class PreOrderTraversableContainer : public virtual TraversableContainer<Data> {
        // Must extend TraversableContainer<Data>

    private:
        // No private data members

    protected:
        // No protected data members

    public:
        // Destructor
        virtual ~PreOrderTraversableContainer() = default;

        /* ************************************************************************ */

        // Copy assignment
        PreOrderTraversableContainer& operator=(const PreOrderTraversableContainer&) = delete;

        // Move assignment
        PreOrderTraversableContainer& operator=(PreOrderTraversableContainer&&) noexcept = delete;

        /* ************************************************************************ */

        // Comparison operators
        bool operator==(const PreOrderTraversableContainer&) const noexcept = delete;
        bool operator!=(const PreOrderTraversableContainer&) const noexcept = delete;

        /* ************************************************************************ */

        // Specific member function

        using typename TraversableContainer<Data>::TraverseFun;

        virtual void PreOrderTraverse(TraverseFun) const = 0;

        // ✅ FIX: keep it simple, avoid dependent-name issues
        template <typename Accumulator>
        using FoldFun = std::function<Accumulator(const Data&, const Accumulator&)>;

        template <typename Accumulator>
        inline Accumulator PreOrderFold(FoldFun<Accumulator>, Accumulator) const;

        /* ************************************************************************ */

        // Specific member function (inherited from TraversableContainer)

        virtual void Traverse(TraverseFun) const override;
        // Override TraversableContainer member

    };

    /* ************************************************************************** */

    template <typename Data>
    class PostOrderTraversableContainer : public virtual TraversableContainer<Data> {
        // Must extend TraversableContainer<Data>

    private:
        // No private data members

    protected:
        // No protected data members

    public:
        // Destructor
        virtual ~PostOrderTraversableContainer() = default;

        /* ************************************************************************ */

        // Copy assignment
        PostOrderTraversableContainer& operator=(const PostOrderTraversableContainer&) = delete;

        // Move assignment
        PostOrderTraversableContainer& operator=(PostOrderTraversableContainer&&) noexcept = delete;

        /* ************************************************************************ */

        // Comparison operators
        bool operator==(const PostOrderTraversableContainer&) const noexcept = delete;
        bool operator!=(const PostOrderTraversableContainer&) const noexcept = delete;

        /* ************************************************************************ */

        // Specific member function

        using typename TraversableContainer<Data>::TraverseFun;

        virtual void PostOrderTraverse(TraverseFun) const = 0;

        // ✅ FIX: keep it simple, avoid dependent-name issues
        template <typename Accumulator>
        using FoldFun = std::function<Accumulator(const Data&, const Accumulator&)>;

        template <typename Accumulator>
        inline Accumulator PostOrderFold(FoldFun<Accumulator>, Accumulator) const;

        /* ************************************************************************ */

        // Specific member function (inherited from TraversableContainer)

        virtual void Traverse(TraverseFun) const override;
        // Override TraversableContainer member

    };

    /* ************************************************************************** */

} // namespace lasd

#include "traversable.cpp"

#endif // TRAVERSABLE_HPP
