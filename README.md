# STL Extras

File              | Use
------------------|------------------------------------------
vector_map.hpp    | Map-style container based off std::vector
vector_set.hpp    | Set-style container based off std::vector
fixed_vector.hpp  | Version of std::vector that preallocates N items on the stack and also provides fixed_set/fixed_map when used with the above
fixed_string.hpp  | Version of std::string that preallocates space for N-1 characters
fixed_alloc.hpp   | Provides the allocators used to implement fixed_*

## Intro

The standard STL map and set classes perform a separate allocation for every
element, and consequently can have poor memory coherency, and particularly read
performance, for small and medium sizes.

One solution to this can be found in EASTL
(https://github.com/electronicarts/EASTL), which functions as a replacement for
the vendor STL. It provides the classes vector_set and vector_map, which store
all keys and values in a sorted linear array, and use binary search for item
lookup. This has the advantage that iteration over all elements is coherent, and
there are O(log(n)) allocations, or if you reserve() accurately up front, one.

For similar reasons EASTL provides fixed_vector, fixed_set, fixed_map and
fixed_string classes, which go further by pre-allocating space for N items
within the class itself, avoiding any additional allocation in most cases. When
storage for more than N items is needed, the heap is used as a fallback.

If you're using a vendor STL and switching to EASTL is infeasible, but you'd
still like to take advantage of these classes, this repo provides drop-in
equivalents that are based on top of std::vector and std::string.

## Notes

- Vector_set and vector_map mostly behave the same as std::map and std::set, but
  be aware that unlike those classes, insertion, deletion, and key updates
  invalidate existing iterators.

- You can usefully treat vector_set and vector_map as simple arrays of key/value
  pairs, which are guaranteed to be sorted by key.

- If your values are large, copying on reallocation and sorting can become an
  issue with vector_set and vector_map. In which case, either use the original
  classes, perhaps with a slab allocator, or instead store indices into a larger
  fixed array of values.

- A lot of STL implementations these days feature string classes that employ a
  similar trick to fixed_string -- small strings are stored directly in the
  class rather than as a separate allocation.

- The allocators in fixed_alloc.hpp can be used with other STL classes where
  appropriate. Sometimes fixed_vector_alloc in particular can break assumptions,
  because the using class is not expecting to get the same memory back for a
  realloc, or they rebind to allocate different structures. In this case
  fixed_alloc is a better choice.
