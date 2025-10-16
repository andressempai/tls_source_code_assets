#ifndef OBJECT_POINTER_H
#define OBJECT_POINTER_H

#include <type_traits>

template <typename element_t>
class ObjectPointer {
public:
	using element_type = element_t;
	using pointer = std::add_pointer_t<element_type>;
	using reference = std::add_lvalue_reference_t<element_type>;

	ObjectPointer() = default;

	template <typename t>
	ObjectPointer(t* ptr) : ptr_(ptr) {}

	ObjectPointer& operator=(std::nullptr_t)
	{
		ptr_ = nullptr;
		return *this;
	}

	template <typename derived_t, typename = std::enable_if_t<std::is_convertible_v<derived_t, element_type>>>
	ObjectPointer& operator=(derived_t* ptr)
	{
		ptr_ = ptr;
		return *this;
	}

	pointer get() const
	{
		return ptr_;
	}

	void reset()
	{
		ptr_ = nullptr;
	}

	pointer operator->() const
	{
		return ptr_;
	}

	reference operator*() const
	{
		return *ptr_;
	}

	operator pointer () const
	{
		return ptr_;
	}

	operator bool() const
	{
		return ptr_;
	}

private:
	pointer ptr_{};
};

// Deduction guide for ObjectPointer
template <typename element_t>
ObjectPointer(element_t*) -> ObjectPointer<element_t>;

#endif // !OBJECT_POINTER_H