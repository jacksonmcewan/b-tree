//
//  main.cpp
//  P3 CODE
//
//  Created by Jackson McEwan on 10/6/21.
//

#include "main.h"
#include <stdlib.h>

using namespace std;

int main(int argc, const char * argv[])
{
   
    try
    {
      

    }
    
    // CATCH BLOCKS
    
    catch (NoSuchKey &e) // catch block for NoSuchKey
    {
        cout << e.what() << endl;
    }

    catch (DuplicateKey &e) // catch block for DuplicateKey
    {
        cout << e.what() << endl;
    }
    
    catch (OutOfRange &e) // catch block for OutOfRange
    {
        cout << e.what() << endl;
    }
    
    catch (IllegalState &e) // catch block for IllegalState
    {
        cout << e.what() << endl;
    }
    
    catch (...)
    {
        cout << "Unknown error caught in main.cpp\n";
    }
    
}
