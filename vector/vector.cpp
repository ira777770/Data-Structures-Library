#include "vector.hpp"

#include <stdexcept>
#include <algorithm>
#include <utility>

namespace lasd {

    /* ************************************************************************** */
    /* VECTOR */
    /* ************************************************************************** */

    // Specific constructors
    template <typename Data>
    Vector<Data>::Vector(const ulong newsize) {
        size = newsize;
        elem = new Data[size]{};
    }

    template <typename Data>
    Vector<Data>::Vector(const TraversableContainer<Data>& cont)
        : Vector(cont.Size()) {

        ulong index = 0;
        cont.Traverse(
            [this, &index](const Data& dat) {
                elem[index++] = dat;
            }
        );
    }

    template <typename Data>
    Vector<Data>::Vector(MappableContainer<Data>&& cont)
        : Vector(cont.Size()) {

        ulong index = 0;
        cont.Map(
            [this, &index](Data& dat) {
                elem[index++] = std::move(dat);
            }
        );
    }

    // Copy constructor
    template <typename Data>
    Vector<Data>::Vector(const Vector& vec) {
        size = vec.size;
        elem = new Data[size];
        std::copy(vec.elem, vec.elem + size, elem);
    }

    // Move constructor
    template <typename Data>
    Vector<Data>::Vector(Vector&& vec) noexcept {
        std::swap(size, vec.size);
        std::swap(elem, vec.elem);
    }

    // Copy assignment
    template <typename Data>
    Vector<Data>& Vector<Data>::operator=(const Vector& vec) {
        if (this != &vec) {
            Vector<Data> tmp(vec);
            std::swap(*this, tmp);
        }
        return *this;
    }

    // Move assignment
    template <typename Data>
    Vector<Data>& Vector<Data>::operator=(Vector&& vec) noexcept {
        std::swap(size, vec.size);
        std::swap(elem, vec.elem);
        return *this;
    }

    // Comparison operators
    template <typename Data>
    bool Vector<Data>::operator==(const Vector& vec) const noexcept {
        if (size != vec.size)
            return false;

        for (ulong i = 0; i < size; ++i) {
            if (elem[i] != vec.elem[i])
                return false;
        }

        return true;
    }

    template <typename Data>
    bool Vector<Data>::operator!=(const Vector& vec) const noexcept {
        return !(*this == vec);
    }

    // operator[]
    template <typename Data>
    const Data& Vector<Data>::operator[](ulong index) const {
        if (index >= size)
            throw std::out_of_range("Index out of range");
        return elem[index];
    }

    template <typename Data>
    Data& Vector<Data>::operator[](ulong index) {
        if (index >= size)
            throw std::out_of_range("Index out of range");
        return elem[index];
    }

    // Front / Back
    template <typename Data>
    const Data& Vector<Data>::Front() const {
        if (size == 0)
            throw std::length_error("Vector is empty");
        return elem[0];
    }

    template <typename Data>
    Data& Vector<Data>::Front() {
        if (size == 0)
            throw std::length_error("Vector is empty");
        return elem[0];
    }

    template <typename Data>
    const Data& Vector<Data>::Back() const {
        if (size == 0)
            throw std::length_error("Vector is empty");
        return elem[size - 1];
    }

    template <typename Data>
    Data& Vector<Data>::Back() {
        if (size == 0)
            throw std::length_error("Vector is empty");
        return elem[size - 1];
    }

    // Clear
    template <typename Data>
    void Vector<Data>::Clear() {
        delete[] elem;
        elem = nullptr;
        size = 0;
    }

    // Resize
    template <typename Data>
    void Vector<Data>::Resize(const ulong newsize) {
        if (newsize == 0) {
            Clear();
        }
        else if (newsize != size) {
            Data* tmpelem = new Data[newsize]{};
            ulong minsize = (size < newsize) ? size : newsize;

            for (ulong i = 0; i < minsize; ++i)
                tmpelem[i] = std::move(elem[i]);

            delete[] elem;
            elem = tmpelem;
            size = newsize;
        }
    }

    /* ************************************************************************** */
    /* SORTABLE VECTOR */
    /* ************************************************************************** */

    // Specific constructors
    template <typename Data>
    SortableVector<Data>::SortableVector(const ulong newsize)
        : Vector<Data>(newsize) {}

    template <typename Data>
    SortableVector<Data>::SortableVector(const TraversableContainer<Data>& cont)
        : Vector<Data>(cont) {}

    template <typename Data>
    SortableVector<Data>::SortableVector(MappableContainer<Data>&& cont)
        : Vector<Data>(std::move(cont)) {}

    // Copy constructor
    template <typename Data>
    SortableVector<Data>::SortableVector(const SortableVector& vec)
        : Vector<Data>(vec) {}

    // Move constructor
    template <typename Data>
    SortableVector<Data>::SortableVector(SortableVector&& vec) noexcept
        : Vector<Data>(std::move(vec)) {}

    // Copy assignment
    template <typename Data>
    SortableVector<Data>& SortableVector<Data>::operator=(const SortableVector& vec) {
        Vector<Data>::operator=(vec);
        return *this;
    }

    // Move assignment
    template <typename Data>
    SortableVector<Data>& SortableVector<Data>::operator=(SortableVector&& vec) noexcept {
        Vector<Data>::operator=(std::move(vec));
        return *this;
    }

    /* ************************************************************************** */

} // namespace lasd