#ifndef STACK_H
#define STACK_H

#include <array>
#include <cassert>

namespace tls::containers {
	template <typename element_t, std::size_t capacity>
	class stack {
	public:
		using value_type = element_t;
		using size_type = std::size_t;

		void push(const value_type& value)
		{
			assert(top_ < capacity);
			elements_[top_++] = value;
		}

		void pop()
		{
			assert(top_ > 0);
			--top_;
		}

		void clear()
		{
			top_ = 0;
		}

		value_type& top()
		{
			return elements_[top_ - 1];
		}

		const value_type& top() const
		{
			return elements_[top_ - 1];
		}

		bool empty() const
		{
			return top_ == 0;
		}

		size_type size() const
		{
			return top_;
		}
	private:
		std::array<value_type, capacity> elements_{};
		size_type top_{ 0 };
	};
}	// namespace tls::containers

#endif // !STACK_H