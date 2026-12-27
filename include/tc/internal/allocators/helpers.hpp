#ifndef ALLOCATORS_HELPERS_H
#define ALLOCATORS_HELPERS_H

#include <cstddef>
#include <utility>

#ifndef NDEBUG
# include <cassert>
# define TC_ALIGN_ASSERT(ptr, align) assert((reinterpret_cast<uintptr_t>(ptr) % align) == 0)
#else
# define TC_ALIGN_ASSERT(ptr, align)
#endif

namespace tca
{
    template<typename T>
    constexpr T align_up(T size, T align) {
        return (size + align - 1) & ~(align - 1);
    }

    template<typename T>
    T calc_padding_for(T p, std::size_t align) {
        return align_up(p, align) - p;
    }
}

namespace tc
{
    /**
     * Replaces 'obj' with 'new_val' and returns the old value.
     *
     * @param obj
     *      Object to be replaced
     * 
     * @param new_val
     *      Replacement value
     * 
     * @return
     *      Previous value of 'obj'
     *
     * @example
     *      int a = 1;
     *      int old = tc::exchange(a, 2); // old == 1, a == 2
     */
    template<typename T, typename U = T>
    T exchange(T& obj, U&& new_val) {
        T tmp   = std::move(obj);
        obj     = std::move(new_val);
        return tmp;
    }

    /**
     * Rounds 'size' up to the nearest multiple of 'align'.
     *
     * @param size
     *      Value to align
     * 
     * @param align
     *      Alignment (must be a power of two)
     * 
     * @return
     *      Smallest multiple of 'align' that is >= 'size'
     *
     * @example
     *      std::size_t aligned = tca::align_up(13, 8); // 16
     */
    template<typename T>
    constexpr T align_up(T size, T align) {
        return tca::align_up(size, align);
    }
    
    /**
     * Rounds 'size' down to the nearest multiple of 'align'.
     * 'align' must be a power of two.
     * 
     * @example
     *      assert(tc::align_down(10, 4) == 8);
     *      assert(tc::align_down(8,  4) == 8);
     *      assert(tc::align_down(3,  4) == 0);
     *      assert(tc::align_down(7,  1) == 7);
     */
    template<typename T>
    constexpr T align_down(T size, T align) {
        return size & ~(align - 1);
    }

    /**
     * Computes the number of bytes needed to pad {@code p} up to the next
     * multiple of {@code align}.
     *
     * @param p
     *      Current offset
     * 
     * @param align
     *      Alignment (must be a power of two)
     * 
     * @return
     *      Padding size in [0, align)
     *
     * @example
     *      std::size_t pad = tca::calc_padding_for(13, 8); // 3
     */
    template<typename T>
    T calc_padding_for(T p, std::size_t align) {
        return tca::calc_padding_for(p, align);
    }

    /**
     * Checks that 'base + length' does not exceed 'max_length'.
     *
     * @param base
     *      Starting offset
     * 
     * @param length
     *      Interval length
     * 
     * @param max_length
     *      Upper bound
     * 
     * @return
     *      True if 'length <= max_length' and base <= max_length - length;
     *      Otherwise 'false'
     *
     * @example
     *      std::size_t base = 10, length = 5, max = 20;
     *      bool ok = tc::check_bound(base, length, max); // true, because 10 + 5 <= 20
     */
    template<typename T>
    bool check_bound(const T& base, const T& length, const T& max_length) {
        return max_length >= length && max_length - length >= base;
    }

    /**
     * Checks whether 'x' is a power of two.
     * Zero is not considered a power of two.
     * 
     * @example
     *      assert(tc::is_power2(1));
     *      assert(tc::is_power2(2));
     *      assert(tc::is_power2(1024));
     *      assert(!tc::is_power2(0));
     *      assert(!tc::is_power2(3));
     */
    template<typename T>
    bool is_power2(const T& x) {
        return (x != 0) && (x & (x - 1)) == 0;
    }
}

#endif//ALLOCATORS_HELPERS_H