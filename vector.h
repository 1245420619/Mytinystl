#ifndef AFE_VECTOR_H_
#define AFE_VECTOR_H_
#include"uninitialized.h" // uninitialized_copy / uninitialized_fill_n
#include"alloc.h"         // simple_alloc / construct / destroy
#include"algorithm.h"     // copy / copy_backward / fill
#include "iterator.h"     // distance
namespace afe{

template <class T>
class vector {
public:
    typedef simple_alloc<T> data_allocator;

    typedef typename data_allocator::value_type         value_type;
    typedef typename data_allocator::pointer            pointer;
    typedef typename data_allocator::const_pointer      const_pointer;
    typedef typename data_allocator::reference          reference;
    typedef typename data_allocator::const_reference    const_reference;
    typedef typename data_allocator::size_type          size_type;
    typedef typename data_allocator::difference_type    difference_type;
    
    typedef value_type*         iterator;
    typedef const value_type*   const_iterator;
    
public:
    //构造
    vector():start(0),finish(0),end_of_storage(0) { }
    vector(const vector& x);
    explicit vector(size_t n)       { fill_initialize(n,value_type() );}
    vector(size_t n,const value_type& value) { fill_initialize(n,value);}
    vector(int n, const value_type& value)   { fill_initialize(n,value);}
    vector(long n, const value_type& value)  { fill_initialize(n,value);}
    ~vector()                       { destroy(start, finish); deallocate();}

    template <class Inputiter>
    vector(Inputiter first, Inputiter last);

    //迭代器
    iterator begin()                { return start; }
    const_iterator begin() const    { return start; }
    iterator end()                  { return finish; }
    const_iterator end() const      { return finish; }
    
    //容量
    size_t size() const             { return finish-start; }
    size_t capacity() const         { return end_of_storage-start; }
    bool empty() const              { return start==finish; }

    //访问
    reference operator[](size_t n)              { return *(start+n); }
    const_reference operator[](size_t n) const  { return *(start+n); }
    reference front()               { return *start; }
    const_reference front() const   { return *start; }
    reference back()                { return *(finish-1); }
    const_reference back() const    { return *(finish-1); }

    //修改
    void push_back(const value_type& x);
    void insert(iterator position,const value_type& x);
    void insert(iterator position,size_t n,const value_type& x); 
    void pop_back();
    iterator erase(iterator position);
    iterator erase(iterator first,iterator last);
    void clear()                    { erase(start,finish); }
    void resize(size_t new_size,const value_type& x);
    void resize(size_t new_size)    { resize(new_size,value_type()); }

    //赋值
    vector& operator=(const vector& x);

protected:
    iterator start;
    iterator finish;
    iterator end_of_storage;

    void vallocate(iterator position,size_t n,const value_type& x,size_t new_capacity);
    void deallocate();
    void fill_initialize(size_t n,const value_type& x);
    
};

//实现

template <class T>
template <class Inputiter>
vector<T>::vector(Inputiter first, Inputiter last) {
    difference_type n = distance(first, last);
    start = data_allocator::allocate(n);
    finish = start;
    try {
        for (; first != last; ++first, ++finish)
            construct(finish, *first);
    } catch (...) {
        destroy(start, finish);
        data_allocator::deallocate(start, n);
        start = finish = end_of_storage = nullptr;
        throw;
    }
    end_of_storage = finish;
}

template <class T>
vector<T>::vector(const vector& x) : start(0), finish(0), end_of_storage(0) {
    iterator new_start = data_allocator::allocate(x.size());
    start = new_start;
    try {
        finish = uninitialized_copy(x.begin(), x.end(), new_start);
    } catch (...) {
        data_allocator::deallocate(new_start, x.size());
        start = finish = end_of_storage = nullptr;
        throw;
    }
    end_of_storage = finish;
}

template <class T>
void vector<T>::vallocate(iterator position, size_t n, const value_type& x, size_t new_capacity) {
    iterator new_start  = data_allocator::allocate(new_capacity);
    iterator new_finish = new_start;
    try {
        new_finish = uninitialized_copy(start, position, new_start);
        new_finish = uninitialized_fill_n(new_finish, n, x);
        new_finish = uninitialized_copy(position, finish, new_finish);
    } catch (...) {
        for (iterator p = new_start; p != new_finish; ++p)
            p->~T();
        data_allocator::deallocate(new_start, new_capacity);
        throw;
    }

    for (iterator p = start; p != finish; ++p)
        p->~T();
    deallocate();

    start          = new_start;
    finish         = new_finish;
    end_of_storage = new_start + new_capacity;
}

template <class T>
void vector<T>::deallocate() {
    if (start)
        data_allocator::deallocate(start, end_of_storage - start);
}


template <class T>
void vector<T>::fill_initialize(size_t n, const value_type& x) {
    start  = data_allocator::allocate(n);
    finish = start;
    try {
        finish = uninitialized_fill_n(start, n, x);
        end_of_storage = finish;
    } catch (...) {
        destroy(start, finish);
        data_allocator::deallocate(start, n);
        start = finish = end_of_storage = nullptr;
        throw;
    }
}

template <class T>
void vector<T>::push_back(const value_type& x) {
    if (finish != end_of_storage) {
        new (finish) T(x);
        ++finish;
    } else {
        size_type new_cap = capacity() ? capacity() * 2 : 1;
        vallocate(finish, 1, x, new_cap);
    }
}

template <class T>
void vector<T>::insert(iterator position, const value_type& x) {
    insert(position, 1, x);
}

template <class T>
void vector<T>::insert(iterator position, size_t n, const value_type& x) {
    if (n == 0)
        return;
    else if (end_of_storage - finish >= n) {
        iterator old_finish = finish;
        if (finish - position > n) {
            uninitialized_copy(finish - n, finish, finish);
            copy_backward(position, finish - n, old_finish);
            fill(position, position + n, x);
        } else {
            uninitialized_copy(position, finish, position + n);
            fill(position, position + n, x);
        }
        finish = old_finish + n;
    } else {
        size_type need_capacity = capacity() ? capacity() * 2 : 1;
        size_type need_size = size() + n;
        while (need_capacity < need_size)
            need_capacity *= 2;
        vallocate(position, n, x, need_capacity);
    }
}

template <class T>
void vector<T>::pop_back() {
    --finish;
    finish->~T();
}

template <class T>
typename vector<T>::iterator vector<T>::erase(iterator position) {
    if (position + 1 != finish)
        copy(position + 1, finish, position);
    --finish;
    finish->~T();
    return position;
}

template <class T>
typename vector<T>::iterator vector<T>::erase(iterator first, iterator last) {
    if (first == last)
        return first;
    iterator new_finish = copy(last, finish, first);
    for (iterator p = new_finish; p != finish; ++p)
        p->~T();
    finish = new_finish;
    return first;
}

template <class T>
void vector<T>::resize(size_t new_size, const value_type& x) {
    if (new_size < size())
        erase(start + new_size, finish);
    else
        insert(finish, new_size - size(), x);
}

template <class T>
vector<T>& vector<T>::operator=(const vector& x) {
    if (this != &x) {
        if (x.size() > capacity()) {
            iterator new_start = data_allocator::allocate(x.size());
            try {
                uninitialized_copy(x.begin(), x.end(), new_start);
            } catch (...) {
                data_allocator::deallocate(new_start, x.size());
                throw;
            }
            destroy(start, finish);
            deallocate();
            start          = new_start;
            finish         = start + x.size();
            end_of_storage = finish;
        } else if (size() >= x.size()) {
            iterator new_finish = copy(x.begin(), x.end(), start);
            destroy(new_finish, finish);
            finish = new_finish;
        } else {
            copy(x.begin(), x.begin() + size(), start);
            uninitialized_copy(x.begin() + size(), x.end(), finish);
            finish = start + x.size();
        }
    }
    return *this;
}

}

#endif
