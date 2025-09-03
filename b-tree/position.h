//
//  position.h
//  P3 CODE
//
//  Created by Jackson McEwan on 10/6/21.
//

#ifndef position_h
#define position_h

#include "errors.h"
#include "btree.h"
#include "btnode.h"

/*
 * position.txt
 * Copyright (c) 2020 Mark Maloof.  All Rights Reserved.  See LICENSE.
 */

template <typename K> class BTree;

template <typename K>
class Position {

  friend class BTree<K>;

  public:
    Position();
    
    /*
     * If we were storing values, operator[] would return the value for
     * the key k.  Since we are not storing values, operator[] should
     * return the position of the key in the node [0, n-1].
     */
    
    size_t operator[](const K &k) const; // throws IllegalState and NoSuchKey

  private:
    BTNode<K> *v;

}; // Position<K> class


template <typename K>
Position<K>::Position() // default constructor
{
    
    v = nullptr;
    
}



template <typename K>
size_t Position<K>::operator[](const K &key) const // overloaded [] operator
{
        
    if (v == nullptr) // if v does not point to a node
    {
        throw IllegalState("ERROR: pointer object in Position class is not pointing to a node");
    }
    
    for (size_t i = 0; i <= v->n; i++)
    {
        if (key == v->keys[i])
        {
            return i;
        }
        
    }
        
    throw NoSuchKey("ERROR: key not found in Position class\n"); // if not found after iterating
         
}


#endif /* position_h */
