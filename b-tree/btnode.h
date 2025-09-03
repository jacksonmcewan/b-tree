//
//  btnode.h
//  P3 CODE
//
//  Created by Jackson McEwan on 10/6/21.
//

#ifndef btnode_h
#define btnode_h

/*
 * btnode.txt
 * Copyright (c) 2020 Mark Maloof.  All Rights Reserved.  See LICENSE.
 */

template <typename K>
class BTNode {

  public:
    BTNode( size_t t = 2 );
    ~BTNode();
    bool isFull() const;
    bool isInternal() const; // instead of "is not leaf."
    size_t nChildren() const;
    void splitChild( const size_t i );
    size_t t;  // order
    size_t n;  // number of keys in this node (Cormen uses n)
    bool leaf;
    K *keys;
    BTNode<K> **children;

}; // BTNode<K> class


template <typename K>
BTNode<K>::BTNode(size_t t) // node constructor
{
    
    this->t = t;

    keys = new K[(2*t-1)]{};
    children = new BTNode<K> * [2*t]{nullptr};
    
    n = 0;
    leaf = true;
        
}



template <typename K>
BTNode<K>::~BTNode() // node destructor
{
    
    delete [] keys;
    delete [] children;

}



template <typename K>
bool BTNode<K>::isFull() const // isFull method, returns true if node is full
{
    
    if (n == (2*t)-1)
    {
        return true;
    }
    
    else
    {
        return false;
    }
    
}



template <typename K>
bool BTNode<K>::isInternal() const // isInternal method, returns false if node is a leaf
{
    
    if (this->leaf == true)
    {
        return false;
    }
    
    return true;
    
}



template <typename K>
size_t BTNode<K>::nChildren() const // nChildren method, returns the number of children (keys + 1)
{
    
    return n+1;
    
}



template <typename K>
void BTNode<K>::splitChild(const size_t i) // splitChild method
{
    
    BTNode<K> *z = new BTNode<K>(t);
    BTNode<K> *y = children[i];
    
    z->leaf = y->leaf;
    z->n = t-1;
    
    for (size_t j = 0; j < (t-1); j++)
    {
        z->keys[j] = y->keys[j+t];
    }
    
    if (y->leaf == false)
    {
        for (size_t j = 0; j < t; j++)
        {
            z->children[j] = y->children[j+t];
        }
    }
    
    y->n = t - 1;
    
    for (size_t j = n; j >= (i+1); j--)
    {
        children[j+1] = children[j];
    }
    
    children[i+1] = z;
    
    for (size_t j = n; j > i; j--)
    {
        keys[j] = keys[j-1];
    }
    
    keys[i] = y->keys[t-1];
    
    n++;
    
}


#endif /* btnode_h */



