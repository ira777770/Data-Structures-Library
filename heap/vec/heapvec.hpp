#ifndef HEAPVEC_HPP
#define HEAPVEC_HPP

#include "../heap.hpp"
#include "../../vector/vector.hpp"
//#include "../container/container.hpp"
//#include "../container/testable.hpp"
//#include "../../container/traversable.hpp"
//#include "../../container/mappable.hpp"
//#include "../container/linear.hpp"
namespace lasd {
    template <typename Data>
    class Vector;

template <typename Data>
class HeapVec : public virtual Heap<Data>,
    protected Vector<Data> {

private:
  static unsigned long Parent(unsigned long i) noexcept;
  static unsigned long Left(unsigned long i) noexcept;
  static unsigned long Right(unsigned long i) noexcept;

  void HeapifyDown(unsigned long i, unsigned long n) noexcept;
  void HeapifyUp(unsigned long i) noexcept;

public:
  // re-expose Vector interface publicly
  using Vector<Data>::operator[];
  using Vector<Data>::Front;
  using Vector<Data>::Back;
  using Vector<Data>::Size;
  using Vector<Data>::Empty;
  using Vector<Data>::Clear;
  using Vector<Data>::Resize;

  using Vector<Data>::Traverse;
  using Vector<Data>::Map;

  //using Vector<Data>::template Fold;

  template <typename Accumulator>
  using FoldFun = typename TraversableContainer<Data>::template FoldFun<Accumulator>;

  HeapVec() = default;

  HeapVec(const TraversableContainer<Data>&);
  HeapVec(MappableContainer<Data>&&);

  HeapVec(const HeapVec&);
  HeapVec(HeapVec&&) noexcept;

  ~HeapVec() override = default;

  HeapVec& operator=(const HeapVec&);
  HeapVec& operator=(HeapVec&&) noexcept;

  bool operator==(const HeapVec&) const noexcept;
  bool operator!=(const HeapVec&) const noexcept;

  bool IsHeap() const noexcept override;
  void Heapify() noexcept override;

  void Sort() noexcept override;
};

} // namespace lasd

#include "heapvec.cpp"   

#endif // HEAPVEC_HPP
