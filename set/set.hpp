#ifndef SET_HPP
#define SET_HPP

/* ************************************************************************** */

#include "../container/dictionary.hpp"
#include "../container/linear.hpp"
#include "../container/container.hpp"

/* ************************************************************************** */

namespace lasd {

    /* ************************************************************************** */

    template <typename Data>
    class Set : public virtual OrderedDictionaryContainer<Data>,
        public virtual LinearContainer<Data>,
        public virtual ClearableContainer {
        // Must extend OrderedDictionaryContainer<Data>,
        //             LinearContainer<Data>,
        //             ClearableContainer

    private:
        // No private data members

    protected:
        using Container::size; // useful to disambiguate (multiple inheritance)

    public:
        // Destructor
        virtual ~Set() = default;

        /* ************************************************************************ */

        // Copy assignment
        Set& operator=(const Set& val) = delete;
        // Copy assignment of abstract types is not possible.

        // Move assignment
        Set& operator=(Set&& val) noexcept = delete;
        // Move assignment of abstract types is not possible.

        /* ************************************************************************ */

        // Comparison operators
        bool operator==(const Set& val) const noexcept = delete;
        bool operator!=(const Set& val) const noexcept = delete;
        // Comparison of abstract types is not possible (here it is an interface).

    };

    /* ************************************************************************** */

} // namespace lasd

#endif // SET_HPP
