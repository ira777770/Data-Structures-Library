
#ifndef CONTAINER_HPP
#define CONTAINER_HPP

/* ************************************************************************** */

namespace lasd {

	using ulong = unsigned long int;

	/* ************************************************************************** */

	class Container {

	private:
		// No private data members

	protected:
		ulong size = 0;

	public:
		// Destructor
		virtual ~Container() = default;

		/* ************************************************************************ */

		// Copy assignment
		Container& operator=(const Container& val) = delete;
		// Copy assignment of abstract types is not possible.

		// Move assignment
		Container& operator=(Container&& val) noexcept = delete;
		// Move assignment of abstract types is not possible.

		/* ************************************************************************ */

		// Comparison operators
		bool operator==(const Container& val) const noexcept = delete;
		bool operator!=(const Container& val) const noexcept = delete;

		/* ************************************************************************ */

		// Specific member functions
		virtual bool Empty() const noexcept { return (size == 0); }
		virtual ulong Size() const noexcept { return size; }
	};

	/* ************************************************************************** */

	class ClearableContainer : public virtual Container {

	private:
		// No private data members

	protected:
		// No protected data members

	public:
		// Destructor
		virtual ~ClearableContainer() = default;

		/* ************************************************************************ */

		// Copy assignment
		ClearableContainer& operator=(const ClearableContainer& val) = delete;
		// Copy assignment of abstract types is not possible.

		// Move assignment
		ClearableContainer& operator=(ClearableContainer&& val) noexcept = delete;
		// Move assignment of abstract types is not possible.

		/* ************************************************************************ */

		// Comparison operators
		bool operator==(const ClearableContainer& val) const noexcept = delete;
		bool operator!=(const ClearableContainer& val) const noexcept = delete;

		/* ************************************************************************ */

		// Specific member functions
		virtual void Clear() = 0;
	};

	/* ************************************************************************** */

	class ResizableContainer : public virtual ClearableContainer {

	private:
		// No private data members

	protected:
		// No protected data members

	public:
		// Destructor
		virtual ~ResizableContainer() = default;

		/* ************************************************************************ */

		// Copy assignment
		ResizableContainer& operator=(const ResizableContainer& val) = delete;
		// Copy assignment of abstract types is not possible.

		// Move assignment
		ResizableContainer& operator=(ResizableContainer&& val) noexcept = delete;
		// Move assignment of abstract types is not possible.

		/* ************************************************************************ */

		// Comparison operators
		bool operator==(const ResizableContainer& val) const noexcept = delete;
		bool operator!=(const ResizableContainer& val) const noexcept = delete;

		/* ************************************************************************ */

		// Specific member functions
		virtual void Resize(const ulong new_size) = 0;

		/* ************************************************************************ */

		// Specific member function (inherited from ClearableContainer)
		void Clear() override { Resize(0); }
	};

	/* ************************************************************************** */

} // namespace lasd

#endif // CONTAINER_HPP