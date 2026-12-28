#ifndef CD327E81_ED24_4017_ACE4_D0D695356532
#define CD327E81_ED24_4017_ACE4_D0D695356532

#if defined(__clang__) || defined(__GNUC__)
# define TC_ATOMIC_LOAD(var)                __atomic_load_n(var, __ATOMIC_SEQ_CST)
# define TC_ATOMIC_STORE(var, new_val)      __atomic_store_n(var, new_val, __ATOMIC_SEQ_CST)
# define TC_ATOMIC_EXCHANGE(var, new_val)   __atomic_exchange_n(var, new_val, __ATOMIC_SEQ_CST)
#define TC_ATOMIC_INCREMENT_AND_GET(var)    __atomic_add_fetch(var, 1, __ATOMIC_SEQ_CST)
#define TC_ATOMIC_DECREMENT_AND_GET(var)    __atomic_sub_fetch(var, 1, __ATOMIC_SEQ_CST)
#define TC_ATOMIC_GET_AND_ADD(var, delta)   __atomic_fetch_add(var, delta, __ATOMIC_SEQ_CST)
# define TC_ATOMIC_COMPARE_AND_SET(var, expected, new_val)      __atomic_compare_exchange_n(var, expected, new_val, false, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST)
# define TC_ATOMIC_WEAK_COMPARE_AND_SET(var, expected, new_val) __atomic_compare_exchange_n(var, expected, new_val, true, __ATOMIC_RELAXED, __ATOMIC_RELAXED)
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
    volatile T m_val;
public:
    /**
     * Constructs an atomic object with a value-initialized stored value.
     *
     * For arithmetic types this initializes the stored value to zero.
     */
    atomic() :
        m_val {}
    {
    }
    
    /**
     * Constructs an atomic object with a value-initialized stored value.
     *
     * For arithmetic types this initializes the stored value to zero.
     */
    atomic(T x) :
        m_val(x)
    {
    }
    
    /**
     * Atomically loads the current value.
     *
     * @return
     *      The current stored value.
     */
    T get() const;
    
    /**
     * Atomically stores value.
     *
     * @param v
     *      Value to store.
     */
    void set(T v);
    
    /**
     * Atomically replaces the stored value with 'v'.
     *
     * @param v
     *      Value to store.
     * 
     * @return
     *      The previous stored value.
     */
    T get_and_set(T v);
    
    /**
     * Atomically adds 'delta' to the stored value.
     *
     * @param delta
     *      Value to add.
     * 
     * @return
     *      The stored value before the addition.
     */
    T get_and_add(T delta);

    /**
     * Atomically compares the stored value with 'expected' and, if
     * equal, replaces it with 'update'.
     *
     * Uses sequential consistency.
     *
     * @param expected
     *      Value to compare against.
     * 
     * @param update
     *      Value to store if the comparison succeeds.
     * 
     * @return
     *      true if the stored value was replaced, false otherwise.
     */
    bool compare_and_set(T expected, T update);
    
    /**
     * Atomically compares the stored value with 'expected' and,
     * if equal, replaces it with 'update'.
     *
     * Uses sequential consistency for both the comparison and the exchange.
     *
     * @param expected
     *      Value to compare against.
     * 
     * @param update
     *      Value to store if the comparison succeeds.
     * 
     * @return
     *      The value that was actually present in memory at the moment of
     *         the operation:
     *         on success: the previous stored value (which equals expected);
     *         on failure: the current stored value that prevented the exchange.
     *
     * @see compare_and_set
     */
    T compare_and_exchange(T expected, T update);

    /**
     * Weakly compares the stored value with 'expected' and, if
     * equal, replaces it with 'update'.
     *
     * Uses relaxed memory ordering and may fail spuriously.
     *
     * @param expected
     *      Value to compare against.
     * 
     * @param update
     *      Value to store if the comparison succeeds.
     * 
     * @return
     *      true if the stored value was replaced, false otherwise.
     */
    bool weak_compare_and_set(T expected, T update);
    
    /**
     * Atomically decrements the stored value.
     *
     * @return
     *      The stored value after decrementing.
     */
    T decrement_and_get();
    
    /**
     * Atomically increments the stored value.
     *
     * @return
     *      The stored value after incrementing.
     */
    T increment_and_get();

    /**
     * Prefix increment operator.
     *
     * Atomically increments the stored value and returns the new value.
     *
     * @return
     *      The stored value after incrementing.
     */
    T operator++ () {
        return increment_and_get();
    }
    
    /**
     * Postfix increment operator.
     *
     * Atomically increments the stored value and returns the value it had
     * before the increment.
     *
     * @return
     *      The stored value before incrementing.
     */
    T operator++ (int) {
        return increment_and_get() - 1;
    }
    
    /**
     * Prefix decrement operator.
     *
     * Atomically decrements the stored value and returns the new value.
     *
     * @return
     *      The stored value after decrementing.
     */
    T operator-- () {
        return decrement_and_get();
    }
    
    /**
     * Postfix decrement operator.
     *
     * Atomically decrements the stored value and returns the value it had
     * before the decrement.
     *
     * @return
     *      The stored value before decrementing.
     */
    T operator-- (int) {
        return decrement_and_get() + 1;
    }

     /**
     * Assigns 'new_val' to the stored value.
     *
     * Atomically stores 'new_val' and returns the assigned value, mirroring the
     * result of the built-in assignment expression.
     *
     * @param new_val
     *      Value to store.
     * 
     * @return
     *      The assigned value, 'new_val'.
     */
    T operator= (T new_val) {
        set(new_val);
        return new_val;
    }
private:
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
    T atomic<T>::get_and_set(T v) {
        return TC_ATOMIC_EXCHANGE(&m_val, v);
    }

    template<typename T>
    T atomic<T>::get_and_add(T delta) {
        return TC_ATOMIC_GET_AND_ADD(&m_val, delta);
    }
    
    template<typename T>
    bool atomic<T>::compare_and_set(T expected, T update) {
        return TC_ATOMIC_COMPARE_AND_SET(&m_val, &expected, update);
    }
    
    template<typename T>
    T atomic<T>::compare_and_exchange(T expected, T update) {
        TC_ATOMIC_COMPARE_AND_SET(&m_val, &expected, update);
        return expected;
    }

    template<typename T>
    bool atomic<T>::weak_compare_and_set(T expected, T update) {
        return TC_ATOMIC_WEAK_COMPARE_AND_SET(&m_val, &expected, update);
    }

    template<typename T>
    T atomic<T>::decrement_and_get() {
        return TC_ATOMIC_DECREMENT_AND_GET(&m_val);
    }
    
    template<typename T>
    T atomic<T>::increment_and_get() {
        return TC_ATOMIC_INCREMENT_AND_GET(&m_val);
    }

} //namespace tc

#endif /* CD327E81_ED24_4017_ACE4_D0D695356532 */
