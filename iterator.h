#ifndef AFE_QUEUE_H
#define AFE_QUEUE_H
#include"deque.h"       // queue 默认 Container
#include"vector.h"      // priority_queue 默认 Container
#include"functional.h"  // less
#include"algorithm.h"   // make_heap / push_heap / pop_heap
namespace afe{

template <class T, class Container = deque<T> >
class queue {
public:
    typedef typename Container::value_type          value_type;
    typedef typename Container::size_type           size_type;
    typedef typename Container::reference           reference;
    typedef typename Container::const_reference     const_reference;

    //容量
    bool empty() const              { return c.empty(); }
    size_type size() const          { return c.size(); }

    //访问
    reference front()               { return c.front(); }
    const_reference front() const   { return c.front(); } 
    reference back()                { return c.back(); }
    const_reference back()  const   { return c.back(); } 
    
    //修改
    void push(const T& x)           { c.push_back(x); }
    void pop()                      { c.pop_front(); }

    //比较
    friend bool operator==(const queue& x,const queue& y)
        { return x.c==y.c; }
    friend bool operator<(const queue& x,const queue& y)
        { return x.c<y.c; }

protected:
    Container c;

};

template <class T,
          class Container = vector<T>,
          class Compare   = less<typename Container::value_type> >
class priority_queue {
public:
    typedef typename Container::value_type          value_type;
    typedef typename Container::size_type           size_type;
    typedef typename Container::reference           reference;
    typedef typename Container::const_reference     const_reference;

    //构造
    priority_queue() : c(), comp() {}
    explicit priority_queue(const Compare& x) : c(), comp(x) {}

    template <class Inputiter>
    priority_queue(Inputiter first, Inputiter last, const Compare& x) : c(first, last), comp(x) {
        make_heap(c.begin(), c.end(), comp);
    }

    template <class Inputiter>
    priority_queue(Inputiter first, Inputiter last) : c(first, last), comp() {
        make_heap(c.begin(), c.end(), comp);
    }

    //容量
    bool empty() const          { return c.empty(); }
    size_type size() const      { return c.size(); }

    //访问
    const_reference top() const { return c.front(); } 

    //修改
    void push(const value_type& x) {
        c.push_back(x);
        push_heap(c.begin(), c.end(), comp);
    }

    void pop() {
        pop_heap(c.begin(), c.end(), comp);
        c.pop_back();
    }

protected:
    Container c;
    Compare comp;
    
};

}
#endif
