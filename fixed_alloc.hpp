//
// fixed_alloc.hpp
//
// Provides 'fixed' allocators and associated container types. These use
// a fixed amount of local stack memory rather than allocating on the heap,
// while still spilling to the heap if the container becomes too large.
//
// Their use for local variables is highly encouraged, as it avoids the expense
// and often lock overhead of heap allocation.
//
// Andrew Willmott
//

#ifndef FIXED_ALLOC_H
#define FIXED_ALLOC_H

#include <memory>
#include <stdlib.h>

#ifndef FA_ASSERT
    #define FA_ASSERT(X)
#endif
#ifndef FA_LOG
    #define FA_LOG(...)
#endif

namespace std
{
    //
    // fixed_vector_alloc
    //
    // This is a minimal fixed allocator only for use with containers that grow a single fixed
    // block of memory, such that effectively treating each new alloc as a realloc of the original
    // is valid. It is not swappable or movable.
    //

    template <typename T, int N> class alignas(T) fixed_vector_alloc
    {
    public:
        typedef size_t size_type;

        typedef T* pointer;
        typedef T  value_type;

        // To support things like swap and move, we would have to be able to fix up internal pointers like _m_begin,
        // and also block copy the local data. The former currently doesn't seem possible, and the latter expensive, so
        // we just don't support this.
        using is_always_equal                        = std::false_type;
        using propagate_on_container_copy_assignment = std::false_type;
        using propagate_on_container_move_assignment = std::false_type;
        using propagate_on_container_swap            = std::false_type;

        uint8_t local_data[N * sizeof(T)];

        fixed_vector_alloc()
        {
            FA_LOG("%p fixed_vector_alloc::fixed_vector_alloc\n", this);
        }

        ~fixed_vector_alloc()
        {
            FA_LOG("%p fixed_vector_alloc::~fixed_vector_alloc\n", this);
        }

        fixed_vector_alloc(const fixed_vector_alloc& other)
        {
            FA_LOG("%p fixed_vector_alloc::fixed_vector_alloc(const fixed_vector_alloc& v)\n", this);
        }

        template <class _Up> struct rebind
        {
            using other = fixed_vector_alloc<_Up, N>;  // This is likely for some node or bucket allocator -- we use the same 'N' as a reasonable proxy.
        };

        template <class U> fixed_vector_alloc(const fixed_vector_alloc<U, N>&)
        {
            FA_LOG("%p fixed_vector_alloc::rebind<U>\n", this);
        }

        pointer allocate(size_type n)
        {
            FA_LOG("%p fixed_vector_alloc::allocate %ld\n", this, n);
            if (n <= N)
                return (pointer) local_data;

            FA_LOG("  malloc %ld\n", n);
            return static_cast<pointer>(malloc(n * sizeof(T)));
        }

        void deallocate(pointer p, size_type n)
        {
            FA_LOG("%p fixed_vector_alloc::deallocate %ld\n", this, n);
            if (n <= N)
            {
                FA_ASSERT(p == (void*) local_data);
                return;
            }

            FA_LOG("  free %ld\n", n);
            free(p);
        }
    };

    template <typename T, typename U, int N> bool operator==(const fixed_vector_alloc<T, N>& a, const fixed_vector_alloc<U, N>& b)
    {
        FA_LOG("fixed_vector_alloc::== %p %p\n", &a, &b);
        return false;
    }
    template <typename T, typename U, int N> bool operator!=(const fixed_vector_alloc<T, N>& a, const fixed_vector_alloc<U, N>& b)
    {
        FA_LOG("fixed_vector_alloc::!= %p %p\n", &a, &b);
        return true;
    }

    //
    // fixed_alloc
    //
    // This is a more generic fixed allocator which can be used with containers that do multiple allocations,
    // and in particular internal allocations via rebind().
    //

    template <typename T, int N> class alignas(alignof(T) < alignof(void*) ? alignof(void*) : alignof(T)) fixed_alloc
    {
    public:
        typedef size_t size_type;

        typedef T* pointer;
        typedef T  value_type;

        // To support things like swap and move, we would have to be able to fix up internal pointers like _m_begin,
        // and also block copy the local data. The former currently doesn't seem possible, and the latter expensive, so
        // we just don't support this.
        using is_always_equal                        = std::false_type;
        using propagate_on_container_copy_assignment = std::false_type;
        using propagate_on_container_move_assignment = std::false_type;
        using propagate_on_container_swap            = std::false_type;

        uint8_t local_data[N * sizeof(T)];
        uint8_t* next = local_data;

        fixed_alloc()
        {
            FA_LOG("%p fixed_alloc::fixed_alloc (%ld)\n", this, sizeof(*this));
        }

        template <class _Up> struct rebind
        {
            using other = fixed_alloc<_Up, N>;  // This is likely for some node or bucket allocator -- we use the same 'N' as a reasonable proxy.
        };

        template <class U> fixed_alloc(const fixed_alloc<U, N>&) : next(0)
        {
            FA_LOG("%p fixed_alloc::rebind<U>\n", this);
        }

        ~fixed_alloc()
        {
            FA_LOG("%p fixed_alloc::~fixed_alloc\n", this);
        }

        fixed_alloc(const fixed_alloc& other)
        {
            FA_ASSERT(next == local_data);  // can't support transferring local allocs
            FA_LOG("%p fixed_alloc::fixed_alloc(const fixed_alloc& v)\n", this);
        }

#ifdef DISABLED  // enable just for sanity-checking propagateXXX
        fixed_alloc(fixed_alloc&& other)
        {
            FA_LOG("%p fixed_alloc::move <- %p\n", this, &other);
        }

        fixed_alloc& operator=(fixed_alloc&& other)
        {
            FA_LOG("%p fixed_alloc::operator move <- %p\n", this, &other);
            return *this;
        }

        fixed_alloc& operator=(const fixed_alloc& other)
        {
            FA_LOG("%p fixed_alloc::operator = %p\n", this, &other);
            return *this;
        }
#endif

        pointer allocate(size_type n)
        {
            FA_LOG("%p fixed_alloc::allocate %ld %p\n", this, n, next);
            n *= sizeof(T);

            if (next && (next - local_data + n) <= sizeof(local_data))
            {
                pointer result = (T*) next;
                next += n;
                return result;
            }

            FA_LOG("  malloc %ld\n", n);
            return static_cast<pointer>(malloc(n));
        }

        void deallocate(pointer p, size_type n)
        {
            FA_LOG("%p fixed_alloc::deallocate %ld\n", this, n);
            uint8_t* p8 = (uint8_t*) p;

            if (p8 >= local_data && p8 <= local_data + sizeof(local_data))
            {
                if (p8 + n * sizeof(T) == next)
                {
                    next = p8;
                    FA_LOG(" (popped)\n");
                }
                else
                {
                    FA_LOG(" (dropped)\n");
                }

                return;
            }

            FA_LOG("  free %ld\n", n);
            free(p);
        }
    };

    template <typename T, typename U, int N> bool operator==(const fixed_alloc<T, N>& a, const fixed_alloc<U, N>& b)
    {
        FA_LOG("fixed_alloc::== %p %p\n", &a, &b);
        return false;
    }

    template <typename T, typename U, int N> bool operator!=(const fixed_alloc<T, N>& a, const fixed_alloc<U, N>& b)
    {
        return true;
    }
}

#endif
