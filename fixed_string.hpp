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
    constexpr int kDefaultFixedStringSize = 64;  // different to kDefaultFIxedContainerSize as libcpp std::string preallocates a larger amount of memory.

    // E.g.,
    //  fixed_string name;
    typedef std::basic_string<char   , std::char_traits<char   >, fixed_vector_alloc<char   , kDefaultFixedStringSize>> fixed_string;
    typedef std::basic_string<wchar_t, std::char_traits<wchar_t>, fixed_vector_alloc<wchar_t, kDefaultFixedStringSize>> fixed_wstring;

    // E.g.,
    //  fixed_string_<256> line;
    template <int N = kDefaultFixedStringSize> using fixed_string_  = std::basic_string<char   , std::char_traits<char   >, fixed_vector_alloc<char   , N + 1>>;
    template <int N = kDefaultFixedStringSize> using fixed_wstring_ = std::basic_string<wchar_t, std::char_traits<wchar_t>, fixed_vector_alloc<wchar_t, N + 1>>;
}

#endif
