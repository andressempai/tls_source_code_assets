#ifndef TIMER_H
#define TIMER_H

#include <tuple>
#include <functional>
#include <type_traits>

template <typename... function_param_t>
using Callback = std::function<void(function_param_t...)>;

template <typename... function_param_t>
class Temporizador {
public:
	template <typename... arg_t>
	Temporizador(float time, bool can_loop, Callback<function_param_t...> callback, arg_t&&... args)
		:	args_{ std::forward<arg_t>(args)... }
		,	callback_{ callback }
		,	max_buffer_{ time }
		,	buffer_{ max_buffer_ }
		,	elapsed_time_{ 0.0f }
		,	can_loop_{ can_loop }
		,	can_be_restarted_{ true }
	{}

	auto consume(float delta_time) -> void
	{
		if (buffer_ > 0.0f)
			if (buffer_ -= delta_time; buffer_ <= 0.0f)
				finish_it();
	}

	auto pause() -> void
	{
		elapsed_time_ = buffer_;
		buffer_ = 0.0f;
	}

	auto resume() -> void
	{
		buffer_ = elapsed_time_;
		elapsed_time_ = 0.0f;
	}

	auto stop() -> void
	{
		buffer_ = 0.0f;
		elapsed_time_ = 0.0f;
		can_be_restarted_ = false;
	}

	auto finish_it() -> void
	{
		if (callback_)
			callback_(std::get<function_param_t>(args_)...);

		if (can_loop_ and can_be_restarted_)
			buffer_ = max_buffer_;
	}

	auto is_time_up() const
	{
		return buffer_ <= 0.0f;
	}

	auto remaining_time() const
	{
		return buffer_;
	}

private:
	std::tuple<function_param_t...> args_;
	Callback<function_param_t...> callback_;
	float max_buffer_;
	float buffer_;
	float elapsed_time_;
	bool can_loop_;
	bool can_be_restarted_;
};

template <typename... function_param_t>
Temporizador(Callback<function_param_t...>, function_param_t&&...) -> Temporizador<function_param_t...>;

#endif // !TIMER_H