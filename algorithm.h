#ifndef AFE_ALGORITHM_H
#define AFE_ALGORITHM_H
#include"iterator.h"    // difference_type
namespace afe {

//----- copy -----

template <class Intiter, class Outiter>
Outiter copy(Intiter first, Intiter last, Outiter result) {
    while (first != last) {
        *result = *first;
        ++first;
        ++result;
    }
    return result;
}

template <class Intiter, class Outiter>
Outiter copy_backward(Intiter first, Intiter last, Outiter result) {
    while (first != last) {
        --last;
        --result;
        *result = *last;
    }
    return result;
}

//----- fill -----

template <class Fwditer, class T>
void fill(Fwditer first, Fwditer last, const T& value) {
    for (; first != last; ++first)
        *first = value;
}

template <class Outiter, class Size, class T>
Outiter fill_n(Outiter first, Size n, const T& value) {
    while (n > 0) {
        *first = value;
        ++first;
        --n;
    }
    return first;
}

//----- max -----

template <class T>
const T& max(const T& a, const T& b) {
    return a > b ? a : b;
}


//heap


//----- push -----

template <class RandomIter, class Distance, class T>
void __push_heap_aux(RandomIter first, Distance holeindex, Distance topindex, T value) {
    Distance parent = (holeindex - 1) / 2;
    while (holeindex > topindex && *(first + parent) < value) {
        *(first + holeindex) = *(first + parent);
        holeindex            = parent;
        parent               = (holeindex - 1) / 2;
    }
    *(first + holeindex) = value;
}

template <class RandomIter, class Distance, class T, class Compared>
void __push_heap_aux(RandomIter first, Distance holeindex, Distance topindex,T value, Compared comp) {
    Distance parent = (holeindex - 1) / 2;
    while (holeindex > topindex && comp(*(first + parent), value)) {
        *(first + holeindex) = *(first + parent);
        holeindex            = parent;
        parent               = (holeindex - 1) / 2;
    }
    *(first + holeindex) = value;
}


template <class RandomIter, class Distance>
void push_heap_aux(RandomIter first, RandomIter last, Distance*) {
    __push_heap_aux(first, Distance((last - first) - 1), Distance(0), *(last - 1));
}

template <class RandomIter, class Compared, class Distance>
void push_heap_aux(RandomIter first, RandomIter last, Distance*, Compared comp) {
    __push_heap_aux(first, Distance((last - first) - 1), Distance(0), *(last - 1), comp);
}


template <class RandomIter>
void push_heap(RandomIter first, RandomIter last) {
    push_heap_aux(first, last, difference_type(first));
}

template <class RandomIter, class Compared>
void push_heap(RandomIter first, RandomIter last, Compared comp) {
    push_heap_aux(first, last, difference_type(first), comp);
}

//----- adjust -----

template <class RandomIter, class Distance, class T>
void adjust_heap(RandomIter first, Distance holeindex, Distance len, T value) {
    Distance topindex = holeindex;
    Distance rchild   = 2 * holeindex + 2;
    while (rchild < len) {
        if (*(first + rchild) < *(first + rchild - 1))
            --rchild;
        *(first + holeindex) = *(first + rchild);
        holeindex            = rchild;
        rchild               = 2 * (rchild + 1);
    }
    if (rchild == len) {
        *(first + holeindex) = *(first + rchild - 1);
        holeindex            = rchild - 1;
    }
    __push_heap_aux(first, holeindex, topindex, value);
}

template <class RandomIter, class T, class Distance, class Compared>
void adjust_heap(RandomIter first, Distance holeindex, Distance len, T value, Compared comp) {
    Distance topindex = holeindex;
    Distance rchild   = 2 * holeindex + 2;
    while (rchild < len) {
        if (comp(*(first + rchild), *(first + rchild - 1)))
            --rchild;
        *(first + holeindex) = *(first + rchild);
        holeindex            = rchild;
        rchild               = 2 * (rchild + 1);
    }
    if (rchild == len) {
        *(first + holeindex) = *(first + rchild - 1);
        holeindex            = rchild - 1;
    }
    __push_heap_aux(first, holeindex, topindex, value, comp); 
}

//----- make -----

template <class RandomIter, class Distance>
void make_heap_aux(RandomIter first, RandomIter last, Distance*) {
    if (last - first < 2) return;
    Distance len       = last - first;
    Distance holeindex = (len - 2) / 2;
    while (true) {
        adjust_heap(first, holeindex, len, *(first + holeindex));
        if (holeindex == 0) return;
        --holeindex;
    }
}

template <class RandomIter, class Distance, class Compared>
void make_heap_aux(RandomIter first, RandomIter last, Distance*, Compared comp) {
    if (last - first < 2) return;
    Distance len       = last - first;
    Distance holeindex = (len - 2) / 2;
    while (true) {
        adjust_heap(first, holeindex, len, *(first + holeindex), comp);
        if (holeindex == 0) return;
        --holeindex;
    }
}

template <class RandomIter>
void make_heap(RandomIter first, RandomIter last) {
    make_heap_aux(first, last, difference_type(first));
}

template <class RandomIter, class Compared>
void make_heap(RandomIter first, RandomIter last, Compared comp) {
    make_heap_aux(first, last, difference_type(first), comp);
}

//----- pop -----

template <class RandomIter, class Distance, class T>
void pop_heap_aux(RandomIter first, RandomIter last, RandomIter result, T value, Distance*) {
    *result = *first;
    adjust_heap(first, Distance(0), Distance(last - first), value);
}

template <class RandomIter, class T, class Distance, class Compared>
void pop_heap_aux(RandomIter first, RandomIter last, RandomIter result, T value, Distance*, Compared comp) {
    *result = *first;
    adjust_heap(first, Distance(0), Distance(last - first), value, comp);
}

template <class RandomIter>
void pop_heap(RandomIter first, RandomIter last) {
    if (last - first >= 2) {
        pop_heap_aux(first, last - 1, last - 1, *(last - 1), difference_type(first));
    }
}

template <class RandomIter, class Compared>
void pop_heap(RandomIter first, RandomIter last, Compared comp) {
    if (last - first >= 2) {
        pop_heap_aux(first, last - 1, last - 1, *(last - 1), difference_type(first), comp);
    }
}

//----- sort -----

template <class RandomIter>
void sort_heap(RandomIter first, RandomIter last) {
    while (last - first > 1) {
        pop_heap(first, last);
        --last;
    }
}

template <class RandomIter, class Compared>
void sort_heap(RandomIter first, RandomIter last, Compared comp) {
    while (last - first > 1) {
        pop_heap(first, last, comp);
        --last;
    }
}

}
#endif
