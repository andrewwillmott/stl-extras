//
// fixed_string.hpp
//
// Version of std::string that stores up to N characters on the stack
//
// Andrew Willmott
//

#ifndef FIXED_STRING_H
#define FIXED_STRING_H

#include "fixed_alloc.hpp"

#include <string>

namespace std
{
    // E.g.,
    //
    //  fixed_string_32 name;
    //  fixed_string<100> address;

    template<int N> using fixed_string  = std::basic_string<char   , std::char_traits<char   >, fixed_alloc<char   , N>>;
    template<int N> using fixed_wstring = std::basic_string<wchar_t, std::char_traits<wchar_t>, fixed_alloc<wchar_t, N>>;

    typedef fixed_string<32> fixed_string_32;
    typedef fixed_string<32> fixed_wstring_32;
    typedef fixed_string<64> fixed_string_64;
    typedef fixed_string<64> fixed_wstring_64;
}

#endif
