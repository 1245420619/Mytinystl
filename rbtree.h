#ifndef AFE_RBTREE_H
#define AFE_RBTREE_H
#include"alloc.h"       // simple_alloc
#include"functional.h"  // identity / less / select1st
#include"pair.h"        // pair
#include"rbtree_node.h" // rebalance...
#include"utility.h"     // swap
namespace afe{

template<class Value,
         class Key        = Value,
         class KeyOfValue = identity<Value>,
         class Compare    = less<Key>,
         class Alloc      = simple_alloc<rbtree_node<Value> > >
class rbtree{
public:
    typedef rbtree_node_base                base_type;
    typedef rbtree_node<Value>              node_type;
    typedef rbtree_node_base*               base_ptr;
    typedef rbtree_node<Value>*             node_ptr;

    typedef rbtree_iterator<Value>          iterator;
    typedef rbtree_iterator<const Value>    const_iterator;
    typedef rbtree                          self;    

    typedef Value                           value_type;
    typedef Value*                          pointer;
    typedef const Value*                    const_pointer;
    typedef Value&                          reference;
    typedef const Value&                    const_reference;
    typedef size_t                          size_type;
    typedef ptrdiff_t                       difference_type;

    typedef Key                             key_type;
    typedef Compare                         key_compare;
    typedef Alloc                           node_allocator;

    //构造
    explicit rbtree(const Compare& c=Compare()): node_count(0),comp(c) { init(); }
    rbtree(const self& x);   
    ~rbtree(){ clear();put_node(header); }
    self& operator=(const self& x);
    void swap(self& x);

    //迭代器
    iterator begin()                { return leftmost(); }
    const_iterator begin() const    { return leftmost(); }
    iterator end()                  { return iterator(header); }
    const_iterator end() const      { return const_iterator(header); }

    //容量
    bool empty() const          { return node_count==0; }              
    size_t size() const         { return node_count; }
    size_t max_size() const     { return size_t(-1); }

    //观察
    Compare key_comp() const    { return comp; }
    iterator       find(const key_type& k); 
    const_iterator find(const key_type& k) const; 

    //修改
    iterator insert_equal(const value_type& v);
    pair<iterator, bool> insert_unique(const value_type& v);
    void clear();
    
protected:
    size_type node_count;
    node_ptr header;
    Compare comp;

    //访问
    node_ptr& root() const          { return (node_ptr&)header->parent; }
    node_ptr& leftmost() const      { return (node_ptr&)header->left; }
    node_ptr& rightmost() const     { return (node_ptr&)header->right; }
    
    static node_ptr& getleft(node_ptr x)    { return (node_ptr&)(x->left); }
    static node_ptr& getright(node_ptr x)   { return (node_ptr&)(x->right); }
    static node_ptr& getparent(node_ptr x)  { return (node_ptr&)(x->parent); }
    static reference value(node_ptr x)      { return x->value; }
    static const key_type& key(node_ptr x)  { return KeyOfValue()(value(x)); }
    static bool& getcolor(node_ptr x)       { return (bool&)(x->color); }
    
    static node_ptr& getleft(base_ptr x)    { return (node_ptr&)x->left; }
    static node_ptr& getright(base_ptr x)   { return (node_ptr&)x->right; }
    static node_ptr& getparent(base_ptr x)  { return (node_ptr&)x->parent; }
    static reference value(base_ptr x)      { return static_cast<node_ptr>(x)->value; }
    static const key_type& key(base_ptr x)  { return KeyOfValue()(value(static_cast<node_ptr>(x))); }
    static bool& getcolor(base_ptr x)       { return (bool&)(static_cast<node_ptr>(x)->color); }

    static base_ptr  minimum(base_ptr x)   { return base_type::minimum(x); }
    static base_ptr  maximum(base_ptr x)   { return base_type::maximum(x); }
        
    node_ptr get_node()        { return node_allocator::allocate(1); }
    void put_node(node_ptr p)  { node_allocator::deallocate(p,1); }
    node_ptr create_node(const value_type& v);
    node_ptr clone_node(node_ptr x);
    void destroy_node(node_ptr x);

private:
    void init();
    iterator insert(base_ptr x,base_ptr y,const value_type& v);
    node_ptr copy(node_ptr x,node_ptr p);
    void erase(node_ptr x);

};

//实现

template <class Value, class Key, class KeyOfValue, class Compare, class Alloc>
void rbtree<Value, Key, KeyOfValue, Compare, Alloc>::init(){
    header        = get_node();
    header->color = red;
    root()        = 0;
    leftmost()    = header;
    rightmost()   = header;
    node_count    = 0;    
}

template <class Value, class Key, class KeyOfValue, class Compare, class Alloc>
rbtree<Value, Key, KeyOfValue, Compare, Alloc>::rbtree(const self& x) : node_count(0), comp(x.comp){
    init();
    if (x.root() != 0) {
        root()      = copy(x.root(), header);
        leftmost()  = minimum(root());
        rightmost() = maximum(root());
        node_count  = x.node_count;
    }
}

template <class Value, class Key, class KeyOfValue, class Compare, class Alloc>
void rbtree<Value, Key, KeyOfValue, Compare, Alloc>::swap(self& x) {
    afe::swap(header,x.header);
    afe::swap(node_count,x.node_count);
    afe::swap(comp,x.comp);
}

template <class Value, class Key, class KeyOfValue, class Compare, class Alloc>
typename rbtree<Value, Key, KeyOfValue, Compare, Alloc>::self&
rbtree<Value, Key, KeyOfValue, Compare, Alloc>::operator=(const self& x) {
    if (this != &x) {
        self tmp(x);
        swap(tmp);
    }
    return *this;
}

template <class Value, class Key, class KeyOfValue, class Compare, class Alloc>
void rbtree<Value, Key, KeyOfValue, Compare, Alloc>::clear(){
    if (node_count != 0) {
        erase(root());
        leftmost()   = header;
        rightmost()  = header;
        root()       = 0;
        node_count   = 0;
    }
}

template <class Value, class Key, class KeyOfValue, class Compare, class Alloc>
typename rbtree<Value, Key, KeyOfValue, Compare, Alloc>::iterator
rbtree<Value, Key, KeyOfValue, Compare, Alloc>::find(const key_type& k) {
    node_ptr x = root();
    while (x != 0) {
        if (comp(k, key(x))) {
            x = getleft(x);          
        } else if (comp(key(x), k)) {
            x = getright(x);        
        } else {
            return iterator(x); 
        }
    }
    return end();
}

template <class Value, class Key, class KeyOfValue, class Compare, class Alloc>
typename rbtree<Value, Key, KeyOfValue, Compare, Alloc>::const_iterator
rbtree<Value, Key, KeyOfValue, Compare, Alloc>::find(const key_type& k) const {
    node_ptr x = root(); 
    while (x != 0) {
        if (comp(k, key(x))) {
            x = getleft(x);
        } else if (comp(key(x), k)) {
            x = getright(x);
        } else {
            return const_iterator(x);
        }
    }
    return end();
}

template <class Value, class Key, class KeyOfValue, class Compare, class Alloc>
typename rbtree<Value, Key, KeyOfValue, Compare, Alloc>::iterator
rbtree<Value, Key, KeyOfValue, Compare, Alloc>::insert_equal(const value_type& v){
    node_ptr y = header;
    node_ptr x = root();
    while(x != 0){
        y = x;
        x = comp(KeyOfValue()(v), key(x)) ? getleft(x) : getright(x);
    }
    return insert(x,y,v);
}

template <class Value, class Key, class KeyOfValue, class Compare, class Alloc>
pair<typename rbtree<Value, Key, KeyOfValue, Compare, Alloc>::iterator, bool>
rbtree<Value, Key, KeyOfValue, Compare, Alloc>::insert_unique(const value_type& v) {
    node_ptr y = header;
    node_ptr x = root();
    while (x != 0) {
        y = x;
        if (comp(KeyOfValue()(v), key(x))) {
            x = getleft(x);                    
        } else if (comp(key(x), KeyOfValue()(v))) {
            x = getright(x);                   
        } else {
            return pair<iterator, bool>(iterator(x), false);  
        }
    }
    return pair<iterator, bool>(insert(x, y, v), true);
}

template <class Value, class Key, class KeyOfValue, class Compare, class Alloc>
typename rbtree<Value, Key, KeyOfValue, Compare, Alloc>::iterator
rbtree<Value, Key, KeyOfValue, Compare, Alloc>::insert(base_ptr x,base_ptr y,const value_type& v){
    node_ptr z;
    if(y == header||x != 0||comp(KeyOfValue()(v), key(y))){
        z = create_node(v);
        getleft(y) = z;            
        if(y==header){
            root() = z;
            rightmost() = z;
        }else if(y == leftmost())
            leftmost() = z;  
    }else{
        z = create_node(v);
        getright(y) = z;   
        if(y == rightmost())
            rightmost() = z;
    }
    z->parent = y;
    rbtree_rebalance(z,header->parent);
    ++node_count;
    return iterator(z);
}

template <class Value, class Key, class KeyOfValue, class Compare, class Alloc>
typename rbtree<Value, Key, KeyOfValue, Compare, Alloc>::node_ptr
rbtree<Value, Key, KeyOfValue, Compare, Alloc>::create_node(const value_type& v) {
    node_ptr tmp = get_node();
    construct(&tmp->value, v);
    tmp->color  = red;
    tmp->parent = 0;
    tmp->left   = 0;
    tmp->right  = 0;
    return tmp;
}

template <class Value, class Key, class KeyOfValue, class Compare, class Alloc>
typename rbtree<Value, Key, KeyOfValue, Compare, Alloc>::node_ptr
rbtree<Value, Key, KeyOfValue, Compare, Alloc>::clone_node(node_ptr x) {
    node_ptr tmp = create_node(x->value_field);
    tmp->color = x->color;
    return tmp;
}

template <class Value, class Key, class KeyOfValue, class Compare, class Alloc>
void rbtree<Value, Key, KeyOfValue, Compare, Alloc>::destroy_node(node_ptr x) {
    destroy(&x->value);
    put_node(x);
}

template <class Value, class Key, class KeyOfValue, class Compare, class Alloc>
typename rbtree<Value, Key, KeyOfValue, Compare, Alloc>::node_ptr
rbtree<Value, Key, KeyOfValue, Compare, Alloc>::copy(node_ptr x, node_ptr p) {
    node_ptr top = create_node(value(x));
    top->color   = x->color;
    top->parent  = p;
    try {
        if(x->right)
            top->right = copy(static_cast<node_ptr>(x->right), top);
        if(x->left)
            top->left  = copy(static_cast<node_ptr>(x->left), top);
    } catch (...) {
        erase(top);
        throw;
    }
    return top;
}

template <class Value, class Key, class KeyOfValue, class Compare, class Alloc>
void rbtree<Value, Key, KeyOfValue, Compare, Alloc>::erase(node_ptr x) {
    while (x != 0){
        erase(static_cast<node_ptr>(x->right));
        node_ptr y = static_cast<node_ptr>(x->left);
        destroy_node(x);
        x = y;
    }
}

}
#endif
