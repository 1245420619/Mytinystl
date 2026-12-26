#ifndef AFE_RBTREE_NODE_H
#define AFE_RBTREE_NODE_H
#include"iterator.h"   // bidirectional_iterator_tag / iterator_traits
namespace afe{

const bool red=0;
const bool black=1;

struct rbtree_node_base{
    typedef rbtree_node_base*   base_ptr;

    bool color;
    base_ptr parent;
    base_ptr left;
    base_ptr right;

    static base_ptr minimum(base_ptr x){
        while(x->left != 0)
            x = x->left;
        return x;
    }
    static base_ptr maximum(base_ptr x){
        while(x->right != 0)
            x = x->right;
        return x;
    }
};

template <class T>
struct rbtree_node: public rbtree_node_base {
    typedef rbtree_node*    node_ptr;
    T value;
};

template<class T>
struct rbtree_iterator_base{
    typedef rbtree_node_base::base_ptr      base_ptr;
    typedef rbtree_node<T>*                 node_ptr;
    
    typedef T                               value_type;
    typedef T*                              pointer;
    typedef T&                              reference;
    typedef bidirectional_iterator_tag      iterator_category;
    typedef ptrdiff_t                       difference_type;

    base_ptr node;

    void increment(){
        if(node->right != 0){
            node = node->right;
            while(node->left != 0)
                node = node->left;
        }else{
            base_ptr y = node->parent;
            while(node == y->right){
                node = y;
                y    = y->parent;
            }
            if(node->right != y)
                node = y;
        }
    }

    void decrement(){
        if(node->color == red&&node->parent->parent == node)
            node = node->right;
        else if(node->left != 0){
            base_ptr y = node->left;
            while(y->right != 0)
                y = y->right;
            node = y;
        }else{
            base_ptr y = node->parent;
            while(node == y->left){
                node = y;
                y    = y->parent;
            }
            node = y;
        }
    }
};

template<class T>
struct rbtree_iterator: public rbtree_iterator_base<T> {
    typedef rbtree_iterator_base<T>             base_type;
    typedef typename base_type::base_ptr        base_ptr; 
    typedef typename rbtree_node<T>::node_ptr   node_ptr;
    typedef rbtree_iterator<T>                  iterator;
    typedef rbtree_iterator<const T>            const_iterator;
    typedef rbtree_iterator<T>                  self;

    typedef typename base_type::value_type              value_type;
    typedef typename base_type::pointer                 pointer;
    typedef typename base_type::reference               reference;
    typedef typename base_type::iterator_category       iterator_category;
    typedef typename base_type::difference_type         difference_type;

    using base_type::node;
    using base_type::increment;
    using base_type::decrement;

    rbtree_iterator()               {}
    rbtree_iterator(base_ptr x)     { this->node = x; }
    rbtree_iterator(node_ptr x)     { this->node = x; }
    rbtree_iterator(const self& it) { node = it.node; }

    template <class Other>
    rbtree_iterator(const rbtree_iterator<Other>& it) {
        this->node = it.node;
    }
    
    reference operator*() const { return static_cast<node_ptr>(node)-> value; }
    pointer operator->() const  { return &(operator*()); }

    self& operator++(){ 
        increment();
        return *this;
    }
    self operator++(int){
        self tmp=*this;
        increment();
        return tmp;
    }

    self& operator--(){ 
        decrement();
        return *this;
    }
    self operator--(int){
        self tmp=*this;
        decrement();
        return tmp;
    }

};

template <class T>
bool operator==(const rbtree_iterator<T>& x, const rbtree_iterator<T>& y) {
    return x.node == y.node;
}

template <class T>
bool operator!=(const rbtree_iterator<T>& x, const rbtree_iterator<T>& y) {
    return x.node != y.node;
}

inline void rbtree_rotate_left(rbtree_node_base* x, rbtree_node_base*& root) {
    rbtree_node_base* y = x->right;
    x->right = y->left;
    if (y->left != 0)
        y->left->parent = x;
    y->parent = x->parent;
    if (x == root)
        root = y;
    else if (x == x->parent->left)
        x->parent->left = y;
    else
        x->parent->right = y;
    y->left  = x;
    x->parent = y;
}

inline void rbtree_rotate_right(rbtree_node_base* x, rbtree_node_base*& root){
    rbtree_node_base* y = x->left; 
    x->left = y->right;
    if (y->right != 0)
        y->right->parent = x;
    y->parent = x->parent;
    if (x == root)
        root = y;
    else if (x == x->parent->right)
        x->parent->right = y;
    else
        x->parent->left = y;
    y->right  = x;
    x->parent = y;
}

inline void rbtree_rebalance(rbtree_node_base* x, rbtree_node_base*& root){
    x->color = red;
    while (x != root && x->parent->color == red) {
        if (x->parent == x->parent->parent->left) {
            rbtree_node_base* y = x->parent->parent->right; 
            if (y && y->color == red) {
                x->parent->color         = black;
                y->color                 = black;
                x->parent->parent->color = red;
                x = x->parent->parent;  
            } else {
                if (x == x->parent->right) {
                    x = x->parent;
                    rbtree_rotate_left(x, root);
                }
                x->parent->color         = black;
                x->parent->parent->color = red;
                rbtree_rotate_right(x->parent->parent, root);
            }
        } else {
            rbtree_node_base* y = x->parent->parent->left; 
            if (y && y->color == red) {
                x->parent->color         = black;
                y->color                 = black;
                x->parent->parent->color = red;
                x = x->parent->parent;
            } else {
                if (x == x->parent->left) {
                    x = x->parent;
                    rbtree_rotate_right(x, root);
                }
                x->parent->color         = black;
                x->parent->parent->color = red;
                rbtree_rotate_left(x->parent->parent, root);
            }
        }
    }

    root->color = black;
}

}
#endif
