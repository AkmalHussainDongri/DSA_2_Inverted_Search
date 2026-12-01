#include "inverted.h"

int hash_index(char ch)
{
    if(isalpha((unsigned char)ch))
        return tolower((unsigned char)ch) - 'a';         // It will return from 0 to 25
    if(isdigit((unsigned char)ch))
        return 26;                                        // If digits return 26
    return 27;                                            // if not both then returns 27 for others (special characters)
}