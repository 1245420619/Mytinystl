#ifndef AFE_STACK_H
#define AFE_STACK_H
#include"deque.h"
namespace afe{

//declaration

template <class T, class Container = deque<T> >
class stack {
public:
    typedef typename Container::size_type           size_type;
    typedef typename Container::value_type          value_type;
    typedef typename Container::reference           reference;
    typedef typename Container::const_reference     const_reference;

    //构造
    stack() : c() {}                                                      
    explicit stack(Container&& x) : c(move(x))  {} 
    explicit stack(const Container& x) : c(x)   {}    

    //容量
    bool empty() const          { return c.empty(); }
    size_type size() const      { return c.size(); }

    //访问
    reference top()             { return c.back(); }
    const_reference top() const { return c.back(); }
    
    //修改
    void push(const value_type& x)       { c.push_back(x); }
    void pop()                  { c.pop_back(); }

    //比较
    friend bool operator==(const stack& x, const stack& y)  { return x.c==y.c; }
    friend bool operator<(const stack& x, const stack& y)   { return x.c<y.c; }
    friend bool operator!=(const stack& x, const stack& y)  { return !(x == y); }
    friend bool operator>(const stack& x, const stack& y)   { return y < x; }
    friend bool operator<=(const stack& x, const stack& y)  { return !(y < x); }
    friend bool operator>=(const stack& x, const stack& y)  { return !(x < y); }

protected:
    Container c;

};
}
#endif
