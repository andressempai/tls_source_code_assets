#ifndef META_PROGRAMMING_H
#define META_PROGRAMMING_H

#include <type_traits>
#include <utility>
#include <tuple>

namespace mp {
	template <typename... ts>
	struct type_list{};
	
	template <typename first_list, typename second_list>
	struct pair_list {
		using first = first_list;
		using second = second_list;
	};

	using empty_type_list_t = type_list<>;

	template <typename list>
	struct size;
	
	template <typename list>
	constexpr auto size_v = size<list>::value;
	
	template <template <typename...> typename type_list_like, typename... ts>
	struct size<type_list_like<ts...>> {
		static constexpr auto value = sizeof...(ts);
	};
	
	template <typename list>
	struct is_empty : std::false_type {};
	
	template <typename list>
	constexpr auto is_empty_v = is_empty<list>::value;
	
	template <template <typename...> typename type_list_like>
	struct is_empty<type_list_like<>> : std::true_type {};
	
	template <typename element, typename list>
	struct has_type;
	
	template <typename element, typename list>
	constexpr auto has_type_v = has_type<element, list>::value;

	template <typename element, template <typename...> typename type_list_like, typename... ts>
	struct has_type<element, type_list_like<ts...>> {
		static constexpr auto value = (false || ... || std::is_same_v<element, ts>);
	};
	
	template <typename target, typename list>
	struct get_pos;

	template <typename target, typename list>
	constexpr auto get_pos_v = get_pos<target, list>::value;

	template <typename target, template <typename...> typename type_list_like, typename... ts>
	struct get_pos<target, type_list_like<target, ts...>> {
		static constexpr auto value = 0;
	};

	template <typename target, template <typename...> typename type_list_like, typename head, typename... tail>
	struct get_pos<target, type_list_like<head, tail...>> {
		static constexpr auto value = 1 + get_pos<target, type_list_like<tail...>>::value;
	};
	
	template <std::size_t pos, typename list>
	struct get_nth_type;

	template <std::size_t pos, typename list>
	using get_nth_type_t = typename get_nth_type<pos, list>::type;

	template <template <typename...> typename type_list_like, typename head, typename... tail>
	struct get_nth_type<0, type_list_like<head, tail...>> {
		using type = head;
	};

	template <std::size_t pos, template <typename...> typename type_list_like, typename head, typename... tail>
	struct get_nth_type<pos, type_list_like<head, tail...>> {
		using type = get_nth_type_t<pos - 1, type_list_like<tail...>>;
	};

	template <typename list>
	struct front;
	
	template <typename list>
	using front_t = typename front<list>::type;
	
	template <template <typename...> typename type_list_like, typename head, typename... tail>
	struct front<type_list_like<head, tail...>> {
		using type = head;
	};

	template <typename list, typename element>
	struct push_front;
	
	template <typename list, typename element>
	using push_front_t = typename push_front<list, element>::type;
	
	template <template <typename...> typename type_list_like, typename... ts, typename element>
	struct push_front<type_list_like<ts...>, element> {
		using type = type_list_like<element, ts...>;
	};
	
	template <typename list>
	struct pop_front;
	
	template <typename list>
	using pop_front_t = typename pop_front<list>::type;
	
	template <template <typename...> typename type_list_like, typename head, typename... tail>
	struct pop_front<type_list_like<head, tail...>> {
		using type = type_list_like<tail...>;
	};
	
	template <typename list>
	struct back {
		using type = get_nth_type_t<(size_v<list> - 1), list>;
	};
	
	template <typename list>
	using back_t = typename back<list>::type;
	
	template <typename list, typename element>
	struct push_back;
	
	template <typename list, typename element>
	using push_back_t = typename push_back<list, element>::type;
	
	template <template <typename...> typename type_list_like, typename... ts, typename element>
	struct push_back<type_list_like<ts...>, element> {
		using type = type_list_like<ts..., element>;
	};
	
	template <typename list, typename element, bool condition>
	struct push_back_with_condition;
	
	template <typename list, typename element, bool condition>
	using push_back_with_condition_t = typename push_back_with_condition<list, element, condition>::type;
	
	template <typename list, typename element>
	struct push_back_with_condition<list, element, false> {
		using type = list;
	};
	
	template <typename list, typename element>
	struct push_back_with_condition<list, element, true> {
		using type = push_back_t<list, element>;
	};
	
	template <typename in_list, typename out_list, std::size_t counter = size<in_list>::value>
	struct pop_back;

	template <typename in_list, typename out_list, std::size_t counter = size<in_list>::value>
	using pop_back_t = typename pop_back<in_list, out_list, counter>::type;

	template <template <typename...> typename type_list_like, typename last, typename... ts>
	struct pop_back<type_list_like<last>, type_list_like<ts...>, 1> {
		using type = type_list_like<ts...>;
	};

	template <
			template <typename...> typename type_list_like
		,	typename out_list
		,	typename head
		,	typename... tail
		,	std::size_t counter
	>
	struct pop_back<type_list_like<head, tail...>, out_list, counter> {
		using type = pop_back_t<type_list_like<tail...>, push_back_t<out_list, head>, counter - 1>;
	};

	template <std::size_t min, std::size_t max>
	struct make_sequence_range {
		template <std::size_t begin, std::size_t... indexes>
		static constexpr std::index_sequence<begin + indexes...> add(std::index_sequence<indexes...>)
		{
			return {};
		}
	
		using type = decltype(add<min>(std::make_index_sequence<max - min>()));
	};

	template <std::size_t min, std::size_t max>
	using make_sequence_range_t = typename make_sequence_range<min, max>::type;

	template <typename sequence, typename list>
	struct range_copy_list;

	template <typename sequence, typename list>
	using range_copy_list_t = typename range_copy_list<sequence, list>::type;
	
	template <std::size_t... indexes, typename list>
	struct range_copy_list<std::index_sequence<indexes...>, list> {
		using type = type_list<get_nth_type_t<indexes, list>...>;
	};
	
	template <typename destination_list, typename origin_list>
	struct merge_list;
	
	template <typename destination_list, typename origin_list>
	using merge_list_t = typename merge_list<destination_list, origin_list>::type;
	
	template <template <typename...> typename type_list_like, typename... ts>
	struct merge_list<type_list_like<ts...>, type_list_like<>> {
		using type = type_list_like<ts...>;
	};
	
	template <template <typename...> typename type_list_like, typename... destination_elements, typename... origin_elements>
	struct merge_list<type_list_like<destination_elements...>, type_list_like<origin_elements...>> {
		using type = merge_list_t<
				push_back_t<type_list_like<destination_elements...>, front_t<type_list_like<origin_elements...>>>
			,	pop_front_t<type_list_like<origin_elements...>>
		>;
	};
	
	template <typename destination_list, typename... list_to_merge>
	struct merge_several_list;

	template <typename destination_list, typename... list_to_merge>
	using merge_several_list_t = typename merge_several_list<destination_list, list_to_merge...>::type;

	template <typename destination_list>
	struct merge_several_list<destination_list> {
		using type = destination_list;
	};

	template <typename destination_list, typename first_list, typename... tail_list>
	struct merge_several_list<destination_list, first_list, tail_list...> {
		using type = merge_several_list_t<merge_list_t<destination_list, first_list>, tail_list...>;
	};

	template <std::size_t pos, typename element, typename list>
	struct insert;
	
	template <std::size_t pos, typename element, typename list>
	using insert_t = typename insert<pos, element, list>::type;
	
	template <typename element, template <typename...> typename type_list_like, typename... ts>
	struct insert<0, element, type_list_like<ts...>> {
		using type = push_front_t<type_list_like<ts...>, element>;
	};
	
	template <std::size_t pos, typename element, template <typename...> typename type_list_like, typename... ts>
	struct insert<pos, element, type_list_like<ts...>> {
		using in_list = type_list_like<ts...>;
		using types_before_pos = range_copy_list_t<make_sequence_range_t<0, pos>, in_list>;
		using types_from_pos_to_last = range_copy_list_t<make_sequence_range_t<pos, size_v<in_list>>, in_list>;
		using types_before_pos_plus_new_element = push_back_t<types_before_pos, element>;
		using type = merge_list_t<types_before_pos_plus_new_element, types_from_pos_to_last>;
	};
	
	template <std::size_t pos, typename list>
	struct remove_at;
	
	template <std::size_t pos, typename list>
	using remove_at_t = typename remove_at<pos, list>::type;
	
	template <template <typename...> typename type_list_like, typename... ts>
	struct remove_at<0, type_list_like<ts...>> {
		using type = pop_front_t<type_list_like<ts...>>;
	};
	
	template <std::size_t pos, template <typename...> typename type_list_like, typename... ts>
	struct remove_at<pos, type_list_like<ts...>> {
		using in_list = type_list_like<ts...>;
		using types_before_pos = range_copy_list_t<make_sequence_range_t<0, pos>, in_list>;
		using types_after_pos = range_copy_list_t<make_sequence_range_t<pos + 1, size_v<in_list>>, in_list>;
		using type = merge_list_t<types_before_pos, types_after_pos>;
	};
	
	template <typename t, typename list, bool condition = is_empty_v<list>>
	struct get_type_from_list;

	template <typename t, typename list, bool condition = is_empty_v<list>>
	using get_type_from_list_t = typename get_type_from_list<t, list, condition>::type;

	template <typename t, template <typename...> typename type_list_like>
	struct get_type_from_list<t, type_list_like<>, true> {
		using type = void;
	};

	template <typename t, template <typename...> typename type_list_like, typename... ts>
	struct get_type_from_list<t, type_list_like<ts...>, false> {
		using type = std::conditional_t<
				std::is_same_v<t, front_t<type_list_like<ts...>>>
			,	front_t<type_list_like<ts...>>
			,	get_type_from_list_t<t, pop_front_t<type_list_like<ts...>>>
		>;
	};

	template <typename list, template <typename> typename func>
	struct replace_each_type_in_list_with;

	template <typename list, template <typename> typename func>
	using replace_each_type_in_list_with_t = typename replace_each_type_in_list_with<list, func>::type;

	template <template <typename...> typename type_list_like, template <typename> typename func, typename... ts>
	struct replace_each_type_in_list_with<type_list_like<ts...>, func> {
		using type = type_list_like<func<ts>...>;
	};

	template <typename list, template <typename...> typename type_list_like>
	struct transform_to_type_list_like;

	template <typename list, template <typename...> typename type_list_like>
	using transform_to_type_list_like_t = typename transform_to_type_list_like<list, type_list_like>::type;

	template <template <typename...> class source, template <typename...> typename target, typename... ts>
	struct transform_to_type_list_like<source<ts...>, target> {
		using type = target<ts...>;
	};

	template <typename tuple, typename callable, template <typename...> typename type_list_like, typename... ts>
	void for_each_tuple_using_types(tuple& tuple_object, callable&& callable_object, type_list_like<ts...>)
	{
		static_assert((has_type<ts, std::decay_t<decltype(tuple_object)>>::value and ...));
		(callable_object.template operator()<ts>(tuple_object), ...);
	}

	template <typename callable, template <typename...> typename type_list_like, typename... ts>
	void for_each_type(callable&& callable_object, type_list_like<ts...>)
	{
		(callable_object.template operator()<ts>(), ...);
	}

	template <typename from_list, typename to_list, template <typename> typename condition>
	struct copy_list_element_with_condition_meta_function;

	template <typename from_list, typename to_list, template <typename> typename condition>
	using copy_list_element_with_condition_meta_function_t = typename copy_list_element_with_condition_meta_function<
			from_list
		,	to_list
		,	condition
	>::type;

	template <template <typename...> typename type_list_like, typename to_list, template <typename> typename condition>
	struct copy_list_element_with_condition_meta_function<type_list_like<>, to_list, condition> {
		using type = to_list;
	};

	template <
			template <typename...> typename type_list_like
		,	typename out_list
		,	template <typename> typename condition
		,	typename... ts
	>
	struct copy_list_element_with_condition_meta_function<type_list_like<ts...>, out_list, condition> {
		using in_list = type_list_like<ts...>;
		using front_type = front_t<in_list>;
		using type = copy_list_element_with_condition_meta_function_t<
				pop_front_t<in_list>
			,	std::conditional_t<condition<front_type>::value, push_back_t<out_list, front_type>, out_list>
			,	condition
		>;
	};

	template <typename t, template <typename> typename, typename = std::void_t<>>
	struct has_function : std::false_type {};

	template <typename t, template <typename> typename func>
	struct has_function<t, func, std::void_t<func<t>>> : std::true_type {};

	template <typename in_list, typename out_list, template <typename> typename func>
	struct copy_list_element_if_has_function;

	template <typename in_list, typename out_list, template <typename> typename func>
	using copy_list_element_if_has_function_t = typename copy_list_element_if_has_function<in_list, out_list, func>::type;

	template <template <typename...> typename type_list_like, typename out_list, template <typename> typename func>
	struct copy_list_element_if_has_function<type_list_like<>, out_list, func> {
		using type = out_list;
	};

	template <template <typename...> typename type_list_like, typename out_list, template <typename> class func, typename... ts>
	struct copy_list_element_if_has_function<type_list_like<ts...>, out_list, func> {
		using in_list = type_list_like<ts...>;
		using type = copy_list_element_if_has_function_t<
				pop_front_t<in_list>
			,	push_back_with_condition_t<out_list, front_t<in_list>, has_function<front_t<in_list>, func>::value>
			,	func
		>;
	};

	template <template <typename> typename func, typename out_list, typename... ts>
	struct push_back_element_if_has_function;

	template <template <typename> typename func, typename out_list, typename... ts>
	using push_back_element_if_has_function_t = typename push_back_element_if_has_function<func, out_list, ts...>::type;

	template <template <typename> typename func, typename out_list>
	struct push_back_element_if_has_function<func, out_list> {
		using type = out_list;
	};

	template <template <typename> typename func, typename out_list, typename head, typename... tail>
	struct push_back_element_if_has_function<func, out_list, head, tail...> {
		using type = push_back_element_if_has_function_t<
				func
			,	push_back_with_condition_t<out_list, head, has_function<head, func>::value>
			,	tail...
		>;
	};

	template <template <typename...> typename conditional, typename out_list, typename... ts>
	struct conditional_push_back_elements;

	template <template <typename...> typename conditional, typename out_list, typename... ts>
	using conditional_push_back_elements_t = typename conditional_push_back_elements<conditional, out_list, ts...>::type;

	template <template <typename...> typename conditional, typename out_list>
	struct conditional_push_back_elements<conditional, out_list> {
		using type = out_list;
	};

	template <template <typename...> typename conditional, typename out_list, typename head, typename... tail>
	struct conditional_push_back_elements<conditional, out_list, head, tail...> {
		using type = conditional_push_back_elements_t<
				conditional
			,	push_back_with_condition_t<out_list, head, conditional<head>::value>
			,	tail...
		>;
	};

	template <
			template <typename...> typename conditional
		,	typename out_list
		,	template <typename...> typename type_list_like
		,	typename... ts
	>
	struct conditional_push_back_elements<conditional, out_list, type_list_like<ts...>> {
		using type = conditional_push_back_elements_t<conditional, out_list, ts...>;
	};

	template <typename target, template <typename> typename func>
	struct apply_type_metafunction_to {
		using type = typename func<target>::type;
	};

	template <typename target, template <typename> typename func>
	using apply_type_metafunction_to_t = typename apply_type_metafunction_to<target, func>::type;

	template <typename target, template <typename> typename func, bool condition>
	struct apply_type_metafunction_with_condition;

	template <typename target, template <typename> typename func, bool condition>
	using apply_type_metafunction_with_condition_t = typename apply_type_metafunction_with_condition<
			target
		,	func
		,	condition
	>::type;

	template <typename target, template <typename> typename func>
	struct apply_type_metafunction_with_condition<target, func, false> {
		using type = target;
	};

	template <typename target, template <typename> typename func>
	struct apply_type_metafunction_with_condition<target, func, true> {
		using type = apply_type_metafunction_to_t<target, func>;
	};

	template <typename list, template <typename> typename func>
	struct apply_type_metafunction_to_each_element_in_list;

	template <typename list, template <typename> typename func>
	using apply_type_metafunction_to_each_element_in_list_t = typename apply_type_metafunction_to_each_element_in_list<
			list
		,	func
	>::type;

	template <template <typename...> typename type_list_like, template <typename> typename func, typename... ts>
	struct apply_type_metafunction_to_each_element_in_list<type_list_like<ts...>, func> {
		using type = type_list_like<apply_type_metafunction_to_t<ts, func>...>;
	};

	template <typename list, template <typename> typename type_metafunction, template <typename> typename value_metafunction>
	struct apply_type_metafunction_to_each_element_in_list_with_condition;

	template <typename list, template <typename> typename type_metafunction, template <typename> typename value_metafunction>
	using apply_type_metafunction_to_each_element_in_list_with_condition_t =
		typename apply_type_metafunction_to_each_element_in_list_with_condition<
			list
		,	type_metafunction
		,	value_metafunction
	>::type;

	template <
			template <typename...> typename type_list_like
		,	template <typename> typename type_metafunction
		,	template <typename> typename value_metafunction
		,	typename... ts
	>
	struct apply_type_metafunction_to_each_element_in_list_with_condition<
			type_list_like<ts...>
		,	type_metafunction
		,	value_metafunction> {
		using type = type_list_like<
			apply_type_metafunction_with_condition_t<ts, type_metafunction, value_metafunction<ts>::value>...
		>;
	};

	template <typename target, template <typename> typename value_metafunction>
	struct apply_value_metafunction_to {
		static constexpr auto value = value_metafunction<target>::value;
	};

	template <typename target, template <typename> typename func>
	constexpr auto apply_value_metafunction_to_v = apply_value_metafunction_to<target, func>::value;

	template <typename element_to_remove, typename list, bool is_there_element = has_type_v<element_to_remove, list>>
	struct remove_all_elements_from_list;

	template <typename element_to_remove, typename list, bool is_there_element = has_type_v<element_to_remove, list>>
	using remove_all_elements_from_list_t = typename remove_all_elements_from_list<
			element_to_remove
		,	list
		,	is_there_element
	>::type;

	template <typename element_to_remove, typename list>
	struct remove_all_elements_from_list<element_to_remove, list, false> {
		using type = list;
	};

	template <typename element_to_remove, typename list>
	struct remove_all_elements_from_list<element_to_remove, list, true> {
		using type = remove_all_elements_from_list_t<
				element_to_remove
			,	remove_at_t<get_pos_v<element_to_remove, list>, list>
		>;
	};

	template <typename out_list, typename list, int index, bool is_out_bound = (index == -1)>
	struct extract_list_element_to;

	template <typename out_list, typename list, int index, bool is_out_bound = (index == -1)>
	using extract_list_element_to_t = typename extract_list_element_to<out_list, list, index, is_out_bound>::type;

	template <typename out_list, typename list, int index>
	struct extract_list_element_to<out_list, list, index, false> {
		using type = typename extract_list_element_to<
				push_front_t<out_list, get_nth_type_t<index, list>>
			,	list
			,	index - 1
		>::type;
	};

	template <typename out_list, typename list, int index>
	struct extract_list_element_to<out_list, list, index, true> {
		using type = out_list;
	};

	template <typename out_list, typename list, std::size_t index, bool is_out_bound = (index >= size_v<list>)>
	struct extract_list_element_from_index_to_end;

	template <typename out_list, typename list, std::size_t index, bool is_out_bound = (index >= size_v<list>)>
	using extract_list_element_from_index_to_end_t = typename extract_list_element_from_index_to_end<
			out_list
		,	list
		,	index
		,	is_out_bound
	>::type;

	template <typename out_list, typename list, std::size_t index>
	struct extract_list_element_from_index_to_end<out_list, list, index, true> {
		using type = out_list;
	};

	template <typename out_list, typename list, std::size_t index>
	struct extract_list_element_from_index_to_end<out_list, list, index, false> {
		using type = extract_list_element_from_index_to_end_t<
				push_back_t<out_list, get_nth_type_t<index, list>>
			,	list
			,	index + 1
		>;
	};

	template <typename list, std::size_t index>
	struct split;

	template <typename list, std::size_t index>
	using split_t = typename split<list, index>::type;

	template <template <typename...> typename type_list_like, typename head, typename... tail>
	struct split<type_list_like<head, tail...>, 0> {
		using type = pair_list<type_list_like<head>, type_list_like<tail...>>;
	};

	template <template <typename...> typename type_list_like, typename... ts, std::size_t index>
	struct split<type_list_like<ts...>, index> {
		using type = pair_list<
				extract_list_element_to_t<type_list_like<>, type_list_like<ts...>, index>
			,	extract_list_element_from_index_to_end_t<type_list_like<>, type_list_like<ts...>, index + 1>
		>;
	};

	template <typename list>
	struct remove_duplicate_elements_in_list {
		using list_splited = split_t<list, 0>;
		using first_list = typename list_splited::first;
		using second_list = typename list_splited::second;
		using new_list = remove_all_elements_from_list_t<back_t<first_list>, second_list>;
		using type = std::conditional_t<
				is_empty_v<new_list>
			,	first_list
			,	merge_list_t<first_list, typename remove_duplicate_elements_in_list<new_list>::type>
		>;
	};

	template <typename list>
	using remove_duplicate_elements_in_list_t = typename remove_duplicate_elements_in_list<list>::type;

	template <template <typename...> typename type_list_like>
	struct remove_duplicate_elements_in_list<type_list_like<>> {
		using type = type_list_like<>;
	};
};	// namespace mp

#endif	// !META_PROGRAMMING_H