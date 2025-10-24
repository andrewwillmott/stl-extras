//
// fixed_vector.hpp
//
// Version of std::vector that allocates up to N items off the stack
//
// Andrew Willmott
//

#ifndef FIXED_VECTOR_H
#define FIXED_VECTOR_H

#include "fixed_alloc.hpp"

#include <vector>

namespace std
{
    const int kDefaultFixedVectorSize = 32;

    // Unlike std types, we can safely forward-declare vector_set/map, so bring those in here too...
    template<class Key,              class KeyCompare, class Alloc> class vector_set;
    template<class Key, class Value, class KeyCompare, class Alloc> class vector_map;

    // E.g.,
    //  fixed_vector<int> local_indices;
    //  fixed_vector<float, 128> data_vector;
#if defined(_MSC_VER) && defined(_DEBUG)
    // In debug MSVC vector uses rebind for debug data(?) so fixed_vector_alloc is insufficient
    template <class T, int N = kDefaultFixedVectorSize> using fixed_vector = std::vector<T, fixed_alloc<T, N>>;
#else
    template <class T, int N = kDefaultFixedVectorSize> using fixed_vector = std::vector<T, fixed_vector_alloc<T, N>>;
#endif

    // E.g.,
    //  fixed_vector_set<CellID> cells;
    //  fixed_vector_map<int, float> map;
    // If you get an error with these, don't forget you need to include vector_set.hpp/vector_map.hpp too
    template <class T,          int N = kDefaultFixedVectorSize, typename C = std::less<T>> using fixed_vector_set = vector_set<T,    C, fixed_alloc<T, N>>;
    template <class K, class T, int N = kDefaultFixedVectorSize, typename C = std::less<K>> using fixed_vector_map = vector_map<K, T, C, fixed_alloc<std::pair<K, T>, N>>;
}

#endif
