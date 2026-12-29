#ifndef CD327E81_ED24_4017_ACE4_D0D695356532
#define CD327E81_ED24_4017_ACE4_D0D695356532

#include <tc/internal/cpp/lang/traits/sfinae.hpp>
#include <tc/internal/cpp/lang/traits/pointer_traits.hpp>
#include <cstddef>

#if defined(__clang__) || defined(__GNUC__)
# define TC_ATOMIC_LOAD(var)                __atomic_load_n(var, __ATOMIC_SEQ_CST)
# define TC_ATOMIC_STORE(var, new_val)      __atomic_store_n(var, new_val, __ATOMIC_SEQ_CST)
# define TC_ATOMIC_WEAK_COMPARE_AND_SET(var, expected, new_val) __atomic_compare_exchange_n(var, expected, new_val, true, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST)
# elif defined(_MSC_VER)
# error compiler not support
#else
# error compiler not support
#endif    
# include <atomic>

namespace tc
{

template<typename T>
class atomic {
    T m_val;

    /**
     * Type used for arithmetic deltas.
     *
     * For pointer 'T' this is 'std::ptrdiff_t', so deltas are expressed in
     * elements rather than bytes. For non-pointer 'T' this is 'T' itself.
     */
    typedef typename select_if<is_pointer<T>::value, std::ptrdiff_t, T>::type delta_type;
public:
    /**
     * Constructs an atomic object with a value-initialized stored value.
     *
     * For arithmetic types this initializes the stored value to zero; for
     * pointer types it initializes it to nullptr.
     */
    atomic() :
        m_val {}
    {
    }

    /**
     * Constructs an atomic object with the stored value set to 'x'.
     *
     * @param x
     *      Initial value.
     */
    atomic(T x) :
        m_val(x)
    {
    }

    /**
     * Atomically loads the current value.
     *
     * Uses sequential consistency.
     *
     * @return
     *      The current stored value.
     */
    T get() const;

    /**
     * Atomically stores 'v'.
     *
     * Uses sequential consistency.
     *
     * @param v
     *      Value to store.
     */
    void set(T v);

    /**
     * Atomically compares the stored value with 'expected' and,
     * if equal, replaces it with 'update'.
     *
     * Sequentially consistent as a whole. The operation retries on spurious
     * CAS failures and stops on a genuine mismatch.
     *
     * @param expected
     *      Value to compare against.
     * 
     * @param update
     *      Value to store if the comparison succeeds.
     * 
     * @return 
     *      true if the stored value was replaced,
     *      false if the comparison failed because
     *      the stored value differed from 'expected'.
     */
    bool compare_and_set(T expected, T update);

    /**
     * Atomically compares the stored value with 'expected' and,
     * if equal, replaces it with 'update', returning the observed value.
     *
     * Sequentially consistent as a whole. The operation retries on spurious
     * CAS failures and stops on a genuine mismatch.
     *
     * @param expected
     *      Value to compare against.
     * @param update
     *      Value to store if the comparison succeeds.
     * 
     * @return The value that was actually present in memory at the moment of
     *         the operation:
     *         - on success: the previous stored value (equal to 'expected');
     *         - on failure: the current stored value that prevented the exchange.
     */
    T compare_and_exchange(T expected, T update);

    /**
     * Weakly compares the stored value with 'expected' and, if equal,
     * replaces it with 'update'.
     *
     * Sequentially consistent, but may fail spuriously.
     * 
     * @param expected
     *      Value to compare against.
     * 
     * @param update
     *      Value to store if the comparison succeeds.
     * 
     * @return
     *      true if the stored value was replaced,
     *      false otherwise (including spurious failure).
     */
    bool weak_compare_and_set(T expected, T update);

    /**
     * Atomically adds 'delta' to the stored value and returns the new value.
     *
     * Sequentially consistent. For pointer T, 'delta' is expressed in
     * elements (as 'std::ptrdiff_t'), not bytes.
     *
     * @param delta
     *      Value to add.
     * 
     * @return
     *      The stored value after the addition.
     */
    T add_and_get(delta_type delta);

    /**
     * Atomically adds 'delta' to the stored value and returns the previous value.
     *
     * Sequentially consistent. For pointer T, 'delta' is expressed in
     * elements (as std::ptrdiff_t), not bytes.
     *
     * @param delta
     *      Value to add.
     * 
     * @return
     *      The stored value before the addition.
     */
    T get_and_add(delta_type delta);

    /**
     * Atomically increments the stored value and returns the new value.
     *
     * Sequentially consistent.
     *
     * @return
     *      The stored value after incrementing.
     */
    T increment_and_get();

    /**
     * Atomically decrements the stored value and returns the new value.
     *
     * Sequentially consistent.
     *
     * @return
     *      The stored value after decrementing.
     */
    T decrement_and_get();

    /**
     * Atomically transforms the stored value using 'update_func' and
     * returns the new value.
     *
     * Implemented as a CAS loop: load the current value, compute
     * 'update_func(v)', and attempt a weak CAS. On failure the loop retries
     * with the freshly loaded value. Sequentially consistent as a unit.
     *
     * @param update_func
     *      Pure function T(T) mapping the current value to
     *      the desired new value. May be called multiple times
     *      under contention, once per CAS retry, so it must be
     *      free of side effects.
     * 
     * @return
     *      The stored value after the successful update
     *      (the value written by the successful CAS).
     */
    T update_and_get(T (*update_func) (T));

    /**
     * Prefix increment operator.
     *
     * Atomically increments the stored value and returns the new value.
     *
     * @return
     *      The stored value after incrementing.
     */
    T operator++();

    /**
     * Postfix increment operator.
     *
     * Atomically increments the stored value and returns the value it had
     * before the increment.
     *
     * @return
     *      The stored value before incrementing.
     */
    T operator++(int);

    /**
     * Prefix decrement operator.
     *
     * Atomically decrements the stored value and returns the new value.
     *
     * @return
     *      The stored value after decrementing.
     */
    T operator--();

    /**
     * Postfix decrement operator.
     *
     * Atomically decrements the stored value and returns the value it had
     * before the decrement.
     *
     * @return
     *      The stored value before decrementing.
     */
    T operator--(int);
private:
    bool weak_compare_and_exhange_internal(T& expected, T update);
    atomic(const atomic<T>&) = delete;
    atomic<T>& operator= (const atomic<T>&) = delete;
};

    template<typename T>
    T atomic<T>::get() const {
        return TC_ATOMIC_LOAD(&m_val);
    }
    
    template<typename T>
    void atomic<T>::set(T v) {
        TC_ATOMIC_STORE(&m_val, v);
    }

    template<typename T>
    bool atomic<T>::weak_compare_and_exhange_internal(T& expected, T update) {
        return TC_ATOMIC_WEAK_COMPARE_AND_SET(&m_val, &expected, update);
    }
    
    template<typename T>
    bool atomic<T>::weak_compare_and_set(T expected, T update) {
        return weak_compare_and_exhange_internal(expected, update);
    }

    template<typename T>
    T atomic<T>::compare_and_exchange(T expected, T update) {
        T orig = expected;
        while (!weak_compare_and_exhange_internal(expected, update))
        {
            if (orig != expected)
            {
                break;
            }
        }
        return expected;
    }

    template<typename T>
    bool atomic<T>::compare_and_set(T expected, T update) {
        T orig = expected;
        while (!weak_compare_and_exhange_internal(expected, update))
        {
            if (orig != expected)
            {
                return false;
            }
        }
        return true;
    }

    template<typename T>
    T atomic<T>::update_and_get(T (*update_func) (T)) {
        T v;
        T new_v;
        do {
            v = get();
            new_v = update_func(v);
        } while (
            !weak_compare_and_exhange_internal(v, new_v)
        );
        return new_v;
    }

    template<typename T>
    T atomic<T>::get_and_add(delta_type delta) {
        T v;
        do {
            v = get();
        } while (
            !weak_compare_and_exhange_internal(
                v, v + delta
            )
        );
        return v;
    }

    template<typename T>
    T atomic<T>::add_and_get(delta_type delta) {
        return get_and_add(delta) + delta;
    }
    
    template<typename T>
    T atomic<T>::increment_and_get() {
        return add_and_get(static_cast<delta_type>( 1));
    }
    
    template<typename T>
    T atomic<T>::decrement_and_get() {
        return add_and_get(static_cast<delta_type>(-1));
    }

    template<typename T>
    T atomic<T>::operator++() {
        return add_and_get(static_cast<delta_type>(1));
    }
    
    template<typename T>
    T atomic<T>::operator++(int) {
        return get_and_add(static_cast<delta_type>(1));
    }
    
    template<typename T>
    T atomic<T>::operator--() {
        return add_and_get(static_cast<delta_type>(-1));
    }
    
    template<typename T>
    T atomic<T>::operator--(int) {
        return get_and_add(static_cast<delta_type>(-1));
    }

} //namespace tc

#endif /* CD327E81_ED24_4017_ACE4_D0D695356532 */
