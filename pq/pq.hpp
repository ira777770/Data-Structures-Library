
#ifndef PQ_HPP
#define PQ_HPP

/* ************************************************************************** */
#include "../container/linear.hpp"
#include "../container/container.hpp"

/* ************************************************************************** */

namespace lasd {

/* ************************************************************************** */

template <typename Data>
class PQ : public virtual LinearContainer<Data>,
    public virtual ClearableContainer {
  // Must extend LinearContainer<Data>,
  //             ClearableContainer

private:
    // No private data members
protected:
    // No protected data members
public:

  // Destructor
    virtual ~PQ() = default;

  /* ************************************************************************ */

  // Copy assignment
    PQ& operator=(const PQ&) = delete; // Copy assignment of abstract types is not possible.

  // Move assignment
    PQ& operator=(PQ&&) noexcept = delete; // Move assignment of abstract types is not possible.
    // Comparison operators
    bool operator==(const PQ&) const noexcept = delete;
    bool operator!=(const PQ&) const noexcept = delete;
    // Comparison of abstract types might be possible, but here is disabled by template.
  /* ************************************************************************ */

  // Specific member functions

    virtual const Data& Tip() const = 0; // (concrete function must throw std::length_error when empty)
    virtual void RemoveTip() = 0; // (concrete function must throw std::length_error when empty)
    virtual Data TipNRemove() = 0;// (concrete function must throw std::length_error when empty)

    virtual void Insert(const Data&) = 0;// Copy of the value
    virtual void Insert(Data&&) = 0;// Move of the value

    virtual void Change(const ulong, const Data&) = 0;
    virtual void Change(const ulong, Data&&) = 0; 

};

/* ************************************************************************** */

}

#endif
