#ifndef TESTABLE_HPP
#define TESTABLE_HPP

/* ************************************************************************** */

#include "container.hpp"

/* ************************************************************************** */

namespace lasd {

	/* ************************************************************************** */

	template <typename Data>
	class TestableContainer : public virtual Container {
		// Must extend Container

	private:
		// No private data members

	protected:
		// No protected data members

	public:
		// Destructor
		virtual ~TestableContainer() = default;

		/* ************************************************************************ */

		// Copy assignment
		TestableContainer& operator=(const TestableContainer& val) = delete;
		// Copy assignment of abstract types is not possible.

		// Move assignment
		TestableContainer& operator=(TestableContainer&& val) noexcept = delete;
		// Move assignment of abstract types is not possible.

		/* ************************************************************************ */

		// Comparison operators
		bool operator==(const TestableContainer& val) const noexcept = delete;
		bool operator!=(const TestableContainer& val) const noexcept = delete;
		// Comparison of abstract types is not possible.

		/* ************************************************************************ */

		// Specific member function
		virtual bool Exists(const Data& value) const noexcept = 0;
		// Concrete function should not throw exceptions.
	};

	/* ************************************************************************** */

} // namespace lasd

#endif // TESTABLE_HPP