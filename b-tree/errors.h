//
//  errors.h
//  P3 CODE
//
//  Created by Jackson McEwan on 10/6/21.
//

#ifndef errors_h
#define errors_h

#include <iostream>

using namespace std;


class NoSuchKey : public logic_error
{
public:
    NoSuchKey(string = "ERROR: key not found!");
};


class DuplicateKey : public logic_error
{
public:
    DuplicateKey(string = "ERROR: duplicate object!");
};


class OutOfRange : public out_of_range
{
public:
    OutOfRange(string = "ERROR: illegal state!");
};


class IllegalState : public logic_error
{
public:
    IllegalState(string = "ERROR: illegal state!");
};


NoSuchKey::NoSuchKey(string msg) : logic_error (msg)
{
    
}


DuplicateKey::DuplicateKey(string msg) : logic_error (msg)
{
    
}


OutOfRange::OutOfRange(string msg) : out_of_range (msg)
{
    
}


IllegalState::IllegalState(string msg) : logic_error (msg)
{
    
}


#endif /* errors_h */
