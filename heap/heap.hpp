
#ifndef HEAP_HPP
#define HEAP_HPP

/* ************************************************************************** */
#include "../container/linear.hpp"
#include "../container/container.hpp"

/* ************************************************************************** */

namespace lasd {

/* ************************************************************************** */

template <typename Data>
class Heap : public virtual SortableLinearContainer<Data>,
    public virtual ClearableContainer {
  // Must extend SortableLinearContainer<Data>,
  //             ClearableContainer

private:
    // no private data members
protected:
    // no protected data members
public:

  // Destructor
    virtual ~Heap() = default;

  /* ************************************************************************ */

  // Copy assignment
    Heap& operator=(const Heap&) = delete; // Copy assignment of abstract types is not possible.

  // Move assignment
    Heap& operator=(Heap&&) noexcept = delete; // Move assignment of abstract types is not possible.

  /* ************************************************************************ */

  // Specific member functions

  // Returns true if the current linear structure satisfies the heap property
    virtual bool IsHeap() const noexcept = 0;

    // Reorganizes the current linear structure to satisfy the heap property
    virtual void Heapify() noexcept = 0;

};

/* ************************************************************************** */

} // namespace lasd

#endif // HEAP_HPP
