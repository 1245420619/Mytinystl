#ifndef AFE_FUNCTIONAL_H
#define AFE_FUNCTIONAL_H
namespace afe {

template <class Arg1, class Arg2, class Result>
struct binary_function {
    typedef Arg1   first_argument_type;
    typedef Arg2   second_argument_type;
    typedef Result result_type;
};

template <class T>
struct less : public binary_function<T, T, bool> {
    bool operator()(const T& x, const T& y) const { return x < y; }
};

template <class T>
struct greater : public binary_function<T, T, bool> {
    bool operator()(const T& x, const T& y) const { return x > y; }
};

template <class T>
struct equal_to : public binary_function<T, T, bool> {
    bool operator()(const T& x, const T& y) const { return x == y; }
};


template <class T>
struct plus : public binary_function<T, T, T> {
    T operator()(const T& x, const T& y) const { return x + y; }
};

template <class T>
struct minus : public binary_function<T, T, T> {
    T operator()(const T& x, const T& y) const { return x - y; }
};


template <class T>
struct identity {
    const T& operator()(const T& x) const { return x; }
};

template <class Pair>
struct select1st {
    typedef typename Pair::first_type result_type;
    const typename Pair::first_type& operator()(const Pair& p) const {
        return p.first;
    }
};

} 

#endif
