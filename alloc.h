#ifndef AFE_ALLOC_H
#define AFE_ALLOC_H
#include"allocator.h"   // allocate...
namespace afe {

template <class T>
class simple_alloc {
public:
    typedef T            value_type;
    typedef T*           pointer;
    typedef const T*     const_pointer;
    typedef T&           reference;
    typedef const T&     const_reference;
    typedef size_t       size_type;
    typedef ptrdiff_t    difference_type;
    
public:
    static T* allocate(void);
    static T* allocate(size_t n);

    static void deallocate(T *p, size_t n);
    static void deallocate(T *p);

};

//实现

template <class T>
typename simple_alloc<T>::pointer
simple_alloc<T>::allocate(void) {
    return allocator<T>::allocate(1);
}

template <class T>
typename simple_alloc<T>::pointer
simple_alloc<T>::allocate(size_type n) {
    return 0 == n ? 0 : allocator<T>::allocate(n);
}

template <class T>
void simple_alloc<T>::deallocate(pointer p, size_type n) {
    if (0 != n)
        allocator<T>::deallocate(p, n);
}

template <class T>
void simple_alloc<T>::deallocate(pointer p) {
    allocator<T>::deallocate(p, 1);
}

}
#endif
