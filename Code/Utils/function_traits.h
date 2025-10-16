#ifndef FUNCTION_TRAITS_H
#define FUNCTION_TRAITS_H

#include <tuple>
#include <type_traits>

template <typename T>
struct function_traits;

// Partial specialization for function types
template <typename Ret, typename... Args>
struct function_traits<Ret(Args...)> {
    using return_type = Ret;
    using argument_types = std::tuple<Args...>;
    static constexpr std::size_t arity = sizeof...(Args);
};

// Partial specialization for function pointers
template <typename Ret, typename... Args>
struct function_traits<Ret(*)(Args...)> : function_traits<Ret(Args...)> {};

// Partial specialization for member function pointers
template <typename Ret, typename ClassType, typename... Args>
struct function_traits<Ret(ClassType::*)(Args...)> : function_traits<Ret(Args...)> {};

// Partial specialization for const member function pointers
template <typename Ret, typename ClassType, typename... Args>
struct function_traits<Ret(ClassType::*)(Args...) const> : function_traits<Ret(Args...)> {};

// Helper alias templates
template <typename T>
using function_return_type_t = typename function_traits<T>::return_type;

template <typename T>
using function_argument_types_t = typename function_traits<T>::argument_types;

template <typename T>
constexpr std::size_t function_arity_v = function_traits<T>::arity;

#endif // !FUNCTION_TRAITS_H