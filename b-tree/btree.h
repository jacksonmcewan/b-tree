//
//  btree.h
//  P3 CODE
//
//  Created by Jackson McEwan on 10/6/21.
//

#ifndef btree_h
#define btree_h

#include "errors.h"
#include "position.h"
#include "btnode.h"

/*
 * btree.txt
 * Copyright (c) 2020 Mark Maloof.  All Rights Reserved.  See LICENSE.
 */


template <typename K> class Position;

template <typename K>
class BTree {

  public:
    BTree( size_t t = 2 ); // throws OutOfRange for t < 2
    ~BTree();
    void clear();
    bool empty() const;
    Position<K> find( const K & ) const; // throws NoSuchKey
    size_t height() const;
    void insert( const K & ); // B-Tree-Create, B-Tree-Insert, throws DuplicateKey
    size_t nodes() const; // returns the number of nodes in the tree
    void remove( const K & ); // throws NoSuchKey
    size_t size() const;

  private:
    BTNode<K> *root;
    size_t t;  // order of the B-tree
    size_t nn; // number of nodes
    size_t sz; // number of keys

    void clear( BTNode<K> * );
    BTNode<K> *find( BTNode<K> *, const K & ) const;
    size_t height( BTNode<K> * ) const;
    void insert( BTNode<K> *, const K & ); // B-Tree-Insert-Nonfull
    void remove( BTNode<K> *, const K & ); // figures out which case
    void case1( BTNode<K> *, const K & );
    void case2( BTNode<K> *, const size_t, const K & );
    void case3( BTNode<K> *, size_t &, const K & ); // 3a, calls case3b
    void case3b( BTNode<K> *, size_t &, const K & );
    K removePredecessor( BTNode<K> *, const K &  );
    K removeSuccessor( BTNode<K> *, const K & );

    /*
     * Cormen et al. state that we can find, remove, and return the
     * predecessor and successor in one pass down the tree.
     * removePredecessor (rP) and its counterpart are simplified
     * versions of private remove.  In their search for the predecessor/
     * successor, they need to apply Case 3 but not Case 2.  When they
     * reach the leaf containing the key k', they save k', do a case-1
     * removal on k', and return k' back to the case2 method.  To use
     * the case3 method, we must pass a key into removePredecessor and
     * removeSuccessor even though the rP and rS do not use this key in
     * the search for the predecessor or successor, respectively.  This
     * is a bit of a hack, but it lets us avoid writing an identical
     * case3 method that takes only a pointer to a BTNode as an argument.
     */

}; // BTree class


template <typename K>
BTree<K>::BTree(size_t t) // default constructor, throws OutOfRange for t < 2
{
    
    this->t = t;
        
    if (t < 2)
    {
        throw OutOfRange("ERROR: order for B-Tree is out of range!\n");
    }
        
    root = nullptr;
    nn = 0;
    sz = 0;
        
}



template <typename K>
BTree<K>::~BTree() // destructor, make sure to call clear and deallocate all space
{
    
    clear();
    
    nn = 0;
    sz = 0;
        
}



template <typename K>
void BTree<K>::clear() // public clear functions, calls private
{
    
    clear(root);
    root = nullptr;
    
}



template <typename K>
bool BTree<K>::empty() const // checks if the B-Tree is empty, returns a boolean true/false value
{
    
    if (sz == 0)
    {
        return true;
    }
    
    else
    {
        return false;
    }
    
}



template <typename K>
Position<K> BTree<K>::find(const K &key) const // throws NoSuchKey
{
        
    if (empty())
    {
        throw NoSuchKey("ERROR: tree is empty!\n");
    }
        
    Position<K> position;
    position.v = find(root, key);
    
    return position;
    
}


template <typename K>
size_t BTree<K>::height() const // public height, calls private
{
    
    if (!empty())
    {
        return height(root);
    }
    
    return 0;
    
}



template <typename K> // public insert
void BTree<K>::insert(const K &key)
{
            
    BTNode<K> *r = root;
    
    if (empty()) // tree is empty
    {

        r = new BTNode<K>(t);
        r->n++;
        r->keys[0] = key;
        
        root = r;
        sz++;
        nn++;
                           
    }
            
    else if (r->n == (2*t - 1)) // node is full
    {
        
        if (r == root)
        {
            nn++;
        }
                                
        BTNode<K> *s = new BTNode<K>(t);
        root = s;
                        
        s->leaf = false;
        s->n = 0;
        s->children[0] = r;
        
        s->splitChild(0);
        nn++;
        
        insert(s, key);
        sz++;
        
        
    }
    
    else // node is not full
    {
        
        insert(r, key);
        sz++;
        
    }
        
}



template <typename K>
size_t BTree<K>::nodes() const // nodes method, returns the number of nodes in the tree
{
    return nn;
}



template <typename K>
void BTree<K>::remove(const K &key) // public remove, throws NoSuchKey
{
        
    if (!empty()) // checks to see if the tree is empty
    {
        remove(root, key);
    }
        
    else // the tree is entirely empty and deallocated
    {
        throw NoSuchKey("ERROR: tree is empty, nothing to remove\n");
    }
    
}



template <typename K>
size_t BTree<K>::size() const // returns the size of the B-Tree
{
    return sz;
}



template <typename K>
void BTree<K>::clear(BTNode<K> *node) // clears the B-Tree, deallocates spacee
{
        
    if (node != nullptr)
    {
        
        size_t index = 0;
        
        while (index <= node->n) // loops through each child of the node
        {
            
            if (node->children[index] != nullptr)
            {
                clear(node->children[index]); // recursive call to clear each of the node's children
            }
            
            index++;
            
        }
        
        index = 0;

        while (index <= node->n)
        {
            
            node->children[index] = nullptr;
            index++;
            
        }

        delete node; // deletes the node
         
    }
    
    sz = 0;
    nn = 0;
    
}



template <typename K>
BTNode<K> * BTree<K>::find(BTNode<K> *toFind, const K &key) const // private find
{
        
    unsigned long i = 0;
        
    while (i <= ((toFind->n)-1) && key > toFind->keys[i]) // sets i, iterates through the keys
    {
        i++;
    }
        
    if (i < toFind->n && key == toFind->keys[i]) // within the node, searches for the key
    {
        return toFind;
    }
    
    else if (toFind->leaf == true) // the node parameter has no children
    {
        throw NoSuchKey("ERROR: key not found in find()\n");
    }
        
    else
    {
        return find(toFind->children[i], key);
    }
            
}



template <typename K>
size_t BTree<K>::height(BTNode<K> *node) const // private height, returns the height of the B-Tree
{
    
    size_t counter = 0;
    
    if (node == root && nn == 1)
    {
        return 1;
    }
    
    if (node->leaf == false) // can NOT call recursive method on leaf node
    {
        counter = height(node->children[0]);
        counter++;
    }
    
    return counter;
    
}



template <typename K>
void BTree<K>::insert(BTNode<K> *node, const K &key) // private insert
{

    size_t index = 0;

    while (index < node->n)
    {
        if (key == node->keys[index])
        {
            throw DuplicateKey("ERROR: duplicate key!\n");
        }

        index++;
    }

    int i = 1.0*((node->n)-1); // casts from unsigned long to integer, keeps precision

    if (node->isInternal() == false) // if toInsert is a leaf node
    {

        while (i >= 0 && key < node->keys[i]) // iterates through the node, updates keys' locations
        {
            node->keys[i+1] = node->keys[i];
            i--;

        }

        node->keys[i+1] = key;

        node->n++;

    }

    else // to Insert is an internal node (has children)
    {

        while (i >= 0 && key < node->keys[i]) // sets i, iterates through keys
        {
            i--;

        }

        i++;

        if (node->children[i]->n == (2*t-1)) // if node is full
        {

            node->splitChild(i);
            nn++;

            if (key > node->keys[i])
            {
                i++;
            }

        } // end if

        insert(node->children[i], key); // if node is not full, inserts

    } // end else

}




template <typename K>
void BTree<K>::remove(BTNode<K> *node, const K &key) // private remove, figures out which case
{

    size_t index = 0; // index within the node

    while (key > node->keys[index] && index < node->n)
    {
        index++;
    }

    if (node->keys[index] == key && index != node->n) // added the second condition so it wouldn't catch on a ghost key after the last key
    {

        if (node == root && nn == 1)
        {
            case1(node, key);

            if (root->n == 0)
            {
                clear();
            }

        }

        else if (node->leaf == true) // needs to enter this if trying to remove from the root
        {
            case1(node, key);
            return;
        }

        else
        {
            case2(node, index, key);
            return;
        }

    }

    else if (node->leaf == false) // checks to see if the appropriate child has too few keys to remove
    {

        if (node == root && nn == 1)
        {
            return;
        }

        if (node->children[index]->n == (t-1))
        {

            case3(node, index, key);
            remove(node, key);
        }

        else
        {
            remove(node->children[index], key);
        }

    }

    else
    {
        throw NoSuchKey("ERROR: key not found in private remove!\n");
    }

}



template <typename K>
void BTree<K>::case1(BTNode<K> *node, const K &key)  // case 1 remove
{

    size_t index = 0;
    size_t i = 0; // counts in the second loop

    while (key > node->keys[index])
    {
        index++; // this is the index of the one to remove
    }

    for (i = index; i < (node->n)-1; i++)
    {
        node->keys[i] = node->keys[i+1];
    }

    node->n--;

    sz--;

}



template <typename K>
void BTree<K>::case2(BTNode<K> *node, const size_t index, const K &key) // case 2 remove
{
        
    if (node->children[index]->n >= t) // case 2a, looking at the child containing the key that immediately precedes the given key
    {
               
        K predecessor = removePredecessor(node->children[index], key);
        node->keys[index] = predecessor;
                
    }
    
    else if (node->children[index+1]->n >= t) // case 2b, looking at the child containing the key that immediately follows the key
    {

        K successor = removeSuccessor(node->children[index+1], key);
        node->keys[index] = successor;
                                
    }
    
    else if (node->children[index]->n == (t-1) && node->children[index+1]->n == (t-1))
    {
        
        
        BTNode<K> * left = node->children[index];
        BTNode<K> * right = node->children[index+1];
        
        
        size_t precKeys = left->n;
        size_t succKeys = right->n;
        size_t newKeys = precKeys + succKeys + 1; // updates number of keys in the combined node
        
        left->n = newKeys;
        
        size_t newIndex = 0;
        size_t copyIndex = 0;
                     
        left->keys[precKeys] = key; // merges key into the left node
            
        if (index < (node->n) - 1)
        {
            
            for (newIndex = index; newIndex < (node->n - 1); newIndex++) // moves node keys up by one
            {
                node->keys[newIndex] = node->keys[newIndex+1];
            }
        
        }
        
        for (newIndex = precKeys+1; newIndex < newKeys; newIndex++ && copyIndex++)
        {
            left->keys[newIndex] = right->keys[copyIndex]; // copies right child into left, completing the merge
        }
                
        if (right->leaf == false) // copies children from right child over to the new, expanded left child
        {
                     
            for (size_t i = 0; i <= right->n; i++)
            {
                left->children[i + t] = right->children[i];
            }
            
        }
    
        right->n = 0;

        delete right;
        
        nn--;
                
        if (node->n > (index+1)) // repoints child pointers from node if there are more beyond the right sibling
        {
            
            for (size_t i = index; i < (node->n - 1); i++)
            {
                node->children[(i + 1)] = node->children[(i + 2)];
            }

        }
                
        node->n = node->n - 1;
        
        if (node == root && node->n == 0) // accounts for three nodes being taken down to 1
        {
            root = left;
            
            delete node;
            
            nn--;
        }
                                    
        remove(left, key);
                                
    }
    
}



template <typename K>
void BTree<K>::case3(BTNode<K> *node, size_t &childIndex, const K &key) // case 3a remove
{

    // should attempt first on left, then on right

    size_t index = 0;
    BTNode<K> * child = node->children[childIndex];

    if (childIndex != 0 && node->children[childIndex - 1]->n >= t)
    {

        BTNode<K> * leftSibling = node->children[childIndex - 1];

        index = child->n;

        while (index > 0) // moves keys up
        {
            child->keys[index] = child->keys[index-1];
            index--;
        }


        index = child->n + 1;

        if (child->leaf == false) // moves children up
        {

            while (index > 0)
            {
                child->children[index] = child->children[index-1];
                index--;
            }
        }

        child->keys[0] = node->keys[childIndex - 1]; // sets child's first key to the node's last key


        if (child->leaf == false) // accounts for left sibling's last child, do we need to account for more?
        {
            child->children[0] = leftSibling->children[leftSibling->n];
        }

        node->keys[childIndex - 1] = leftSibling->keys[(leftSibling->n) - 1]; // updating first key in nodee

        leftSibling->n = leftSibling->n - 1; // adjusts size of sibling node
        child->n = child->n + 1; // adjusting size of child node

    }

    else if (childIndex != node->n && node->children[childIndex + 1]->n >= t) // steal from right child
    {

        BTNode<K> * rightSibling = node->children[childIndex + 1];

        child->keys[(child->n)] = node->keys[childIndex]; // moves node's last key down to child's last key

        if (rightSibling->leaf == false) // copies first child of sibling into the child if it is an internal node
        {

            child->children[(child->n) + 1] = rightSibling->children[0];

            while (index < rightSibling->n) // moves other siblings up
            {
                rightSibling->children[index] = rightSibling->children[index+1];
                index++;
            }

        }

        node->keys[childIndex] = rightSibling->keys[0]; // first key from sibling is inserted into node's appropriate key

        index = 0;

        while (index < ((rightSibling->n) - 1)) // moves elements forward on sibling's array
        {
            rightSibling->keys[index] = rightSibling->keys[index+1];
            index++;
        }

        rightSibling->n = rightSibling->n - 1; // adjusts size of sibling node
        child->n = child->n + 1; // adjusting size of child node

    }

    else
    {

        if (childIndex != node->n) // pass in childIndex, merge with right sibling
        {
            case3b(node, childIndex, key); // childIndex passed in will merge with its right child (sibling)
        }

        else // pass in left sibling, merge with childIndex
        {

            size_t sibling = childIndex - 1;
            case3b(node, sibling, key); // sibling passed in will merge with its right child (where the child is)

        }

    }



}




template <typename K>
void BTree<K>::case3b(BTNode<K> *node, size_t &leftIndex, const K &key) // case 3b remove
{

    // what is passed in has a right sibling, copies INTO LEFT SIBLING

    BTNode<K> *left = node->children[leftIndex];
    BTNode<K> *right = node->children[leftIndex + 1];

    size_t index = left->n + 1;
    size_t rightIndex = 0;
    size_t newSize = left->n + right->n + 1;
    size_t nodeIndex = 0;

    left->keys[t-1] = node->keys[leftIndex]; // inserts appropriate key from node after the keys in the left child's node

    while (index < newSize) // merges left child and node with right child, places right child at the end
    {

        left->keys[index] = right->keys[rightIndex];

        index++;
        rightIndex++;

    }
    
    nodeIndex = leftIndex;

    while (nodeIndex < (node->n) - 1) // moves keys in node up by one
    {
        node->keys[nodeIndex] = node->keys[nodeIndex+1];
        nodeIndex++;
    }

    node->n = node->n - 1;


    if (right->leaf == false) // copies children from right child over to the new, expanded left child
    {

        for (index = 0; index <= right->n; index++)
        {
            left->children[index + t] = right->children[index];
        }

    }

    left->n = newSize;

    if (leftIndex < node->n) // repoints child pointers from node if there are more beyond the right sibling
    {

        for (size_t i = leftIndex; i < node->n; i++)
        {
            node->children[(i + 1)] = node->children[(i + 2)];
        }

    }

    right->n = 0;

    if (node == root && node->n == 0) // accounts for if the leftover node is an empty root
    {

        size_t i = 0; // counter for keys
        size_t j = 0; // counter for children

        while (i < left->n)
        {
            node->keys[i] = left->keys[i];
            i++;
        }

        while (j <= left->n)
        {
            node->children[j] = left->children[j];
            j++;
        }

        node->n = newSize;

        delete left;
        nn--;

    }

    delete right;
    nn--;

}



template <typename K>
K BTree<K>::removePredecessor(BTNode<K> *node, const K &key)
{
        
    size_t idx = (node->n);
    
    if (node->leaf == true)
    {
    
        K promoteKey = node->keys[idx - 1]; // last key in node is the predecessor
           
        case1(node, promoteKey);
        
        return promoteKey;
    }
    
    else // it is an internal node, traverse to the appropriate child
    {
        
        if (node->children[idx]->n == (t-1) && node->children[idx-1]->n == (t-1))
        {
                    
            case3(node, idx, key); // this gets to case3b, checks and passes in the left sibling
            idx--;
                        
        }
    
        else if (node->children[idx]->n == (t-1))
        {
            
            case3(node, idx, key);
                        
        }
        
        return removePredecessor(node->children[idx], key);
        
    }

}



template <typename K>
K BTree<K>::removeSuccessor(BTNode<K> *node, const K &key)
{

    if (node->leaf == false)
    {
                
        size_t sucChild = 0;
        
        while (key > node->keys[sucChild])
        {
            sucChild++; // finds the child that should contain the key's predecessor
        }
                      
        if (node->children[sucChild]->n == (t-1))
        {
            case3(node, sucChild, key); // performing case 3 on node's right-most child
        }
        
        if (node->leaf == true)
        {
            return removeSuccessor(node, key);
        }
        
        else
        {
            return removeSuccessor(node->children[sucChild], key);
        }
        
    }
    
    else
    {
        
        K promoteKey = node->keys[0]; // first key in node is the successor
        
        size_t index = 0;
                
        while (index < (node->n) - 1)
        {
            node->keys[index] = node->keys[index+1];
            index++;
        }
        
        node->n = node->n - 1;
        sz--;
    
        return promoteKey;
        
    }
    
}



#endif /* btree_h */
