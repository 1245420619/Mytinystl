#ifndef AFE_ALLOCATOR_H
#define AFE_ALLOCATOR_H                        
#include"utility.h"     // forward
#include"type_traits.h" // is_trivially_destructible
namespace afe{

#ifdef __SIZE_TYPE__ 
typedef __SIZE_TYPE__ size_t;
#else
#include <cstddef>
typedef std::size_t size_t;
#endif

template <class T>
class allocator {
public:
    static T* allocate();
    static T* allocate(size_t n);
    static void deallocate(T* ptr);
    static void deallocate(T* ptr, size_t n);
};

//----- allocate -----

template <class T>
T* allocator<T>::allocate() {
    return static_cast<T*>(::operator new(sizeof(T)));
}

template <class T>
T* allocator<T>::allocate(size_t n) {
    if (n == 0)
        return nullptr;
    return static_cast<T*>(::operator new(n * sizeof(T)));
}

// ----- deallocate -----

template <class T>
void allocator<T>::deallocate(T* ptr) {
    if (ptr == nullptr)
        return;
    ::operator delete(ptr);
}

template <class T>
void allocator<T>::deallocate(T* ptr, size_t /*n*/) {
    if (ptr == nullptr)
        return;
    ::operator delete(ptr);
}

// ----- construct -----

template <class T, class... Args>
void construct(T* ptr, Args&&... args) {
    new (ptr) T(forward<Args>(args)...);
}

//----- destroy -----

template <class T>
void destroy_one(T*, true_type) {}

template <class T>
void destroy_one(T* pointer, false_type) {
    if (pointer != nullptr)
        pointer->~T();
}


template <class T>
void destroy_n(T*, T*, true_type) {} 

template <class T>
void destroy_n(T* first, T* last, false_type) {
    while (first != last) {
        destroy(&*first);
        ++first;
    }
}


template <class T>
void destroy(T* pointer) {
    destroy_one(pointer, is_trivially_destructible<T>{});
}//单对象

template <class T>
void destroy(T first, T last) {
    while (first != last) {
        destroy(&*first);
        ++first;
    }
}//迭代器范围

template <class T>
void destroy(T* first, T* last) {
    destroy_n(first, last, is_trivially_destructible<T>{});
}//指针范围

}

#endif
