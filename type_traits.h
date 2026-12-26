#ifndef AFE_TYPE_TRAITS_H
#define AFE_TYPE_TRAITS_H
namespace afe{

template <class...>
using void_t = void;

//----- integral_constant -----

template <class T, T V>
struct integral_constant {
    static constexpr T value = V;
    using value_type = T;
    using type = integral_constant;
    constexpr operator value_type() const noexcept { return value; }
    constexpr value_type operator()() const noexcept { return value; }
};

using true_type  = integral_constant<bool, true>;
using false_type = integral_constant<bool, false>;

//----- remove_reference -----

template <class T>
struct remove_reference {
    typedef T type;
};

template <class T>
struct remove_reference<T&> {
    typedef T type;
};

template <class T>
struct remove_reference<T&&> {
    typedef T type;
};

//----- declval -----（辅助）

template <class T>
T&& declval() noexcept;

//----- is_constructible -----(查询)


template <class T, class Void, class... Args>
struct is_constructible_impl : false_type {};

template <class T, class... Args>
struct is_constructible_impl<T, void_t<decltype(::new T(declval<Args>()...))>, Args...> : true_type {};

template <class T, class... Args>
struct is_constructible : is_constructible_impl<T, void_t<>, Args...> {};

//----- trivially -----（内置）

template <class Tp, class Up>
struct is_trivially_assignable : public integral_constant<bool, __is_trivially_assignable(Tp, Up)> {};

template <class Tp>
struct is_trivially_destructible : public integral_constant<bool, __has_trivial_destructor(Tp)> {};

template <class T, class... Args>
struct is_trivially_constructible : public integral_constant<bool, is_constructible<T, Args...>::value
       && __is_trivially_constructible(T, Args...)> {};

template <class T>
struct is_trivially_copy_constructible : public is_trivially_constructible<T, const T&> {};

//----- lvalue_reference -----(左值) 

template <class T,class = void >
struct __add_lvalue_reference_helper {
    using type = T;
};

template <class T>
struct __add_lvalue_reference_helper<T, void_t<T&> > {
    using type = T&;
};

template <class T>
struct add_lvalue_reference : __add_lvalue_reference_helper<T> {};

template <class T>
struct is_lvalue_reference : public false_type {};

template <class T>
struct is_lvalue_reference<T&> : public true_type {};


}
#endif
