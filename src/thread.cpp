#include <tc/internal/cpp/lang/concurrency/thread.hpp>
#include <tc/internal/cpp/lang/concurrency/mutex.hpp>
#include <tc/internal/cpp/lang/concurrency/runnable.hpp>
#include <tc/internal/cpp/lang/utils/arrays.hpp>
#include <tc/internal/cpp/lang/system.hpp>
#include <cstring>
#include <exception>
#include <iostream>

namespace tc
{
namespace thread_state
{
    const char* to_string(ethread_state state) {
        switch (state)
        {
            case thread_state::created:    return "CREATED";
            case thread_state::runnable:   return "RUNNABLE";
            case thread_state::terminated: return "TERMINATED";
            default:
                return "Undefined thread state";
        }
    }

} //namespace thread_state
} //namespace tc

namespace tc
{
    /**
     * Функция для запуска нового потока.
     * 
     * @param _this
     *      Указатель на объект потока, который владеет реальным потоком ОС.
     */
    void new_thread_start_func(thread* _this);

    /*static */ atomic<unsigned long long> thread::s_total_threads(0);

    thread::thread() :
        thread(nullptr, nullptr, 0)
    {
    }

    thread::thread(runnable* task, const char* thread_name, std::size_t) :
        m_thread(),
        m_runnable(nullptr),
        m_thread_id(0)
    {
        m_thread_id = s_total_threads++;
          
        m_runnable  = task;    
        m_state     = thread_state::created;

        if (thread_name != nullptr)
            set_name(thread_name);
        else
            std::snprintf(m_name, sizeof(m_name), "tc::thread-%llu", m_thread_id);
    }
    
    thread::thread(thread&& t) :
        m_thread(),
        m_runnable(nullptr),
        m_thread_id(0),
        m_state(thread_state::created)
    {
        *this = std::move(t);
    }
    
    thread& thread::operator= (thread&& t) {
        if (&t != this) {
            if (joinable())
            {
                std::terminate();
                // throw_except<illegal_state_exception>("move assignment is invalid! target thread must not be joinable");
            }
            std::swap(m_thread,     t.m_thread);
            std::swap(m_thread_id,  t.m_thread_id);
            std::swap(m_runnable,   t.m_runnable);
            std::swap(m_state,      t.m_state);
            set_name(t.get_name());
        }
        return *this;
    }

    void thread::start() {
        m_state     = thread_state::runnable;
        m_thread    = std::thread(new_thread_start_func, this);
    }

    void new_thread_start_func(thread* _this) {
        try {
            _this->run();
        } catch (const throwable& e1) {
 #if defined(JSTD_ENABLE_CALLTRACE)
            static tc::mutex mutex;
            mutex.lock();
                system::tsprintf("exception in thread\"%s\"\n", _this->get_name());
                e1.print_stack_trace();
            mutex.unlock();
#else
            system::tsprintf("exception in thread \"%s\": %s\n", _this->get_name(), e1.cause());
#endif
        } catch (const std::exception& e2) {
            system::tsprintf("exception in thread \"%s\": %s\n", _this->get_name(), e2.what());
        }
        
        _this->m_state = thread_state::terminated;
    }

    void thread::run() {
        if (m_runnable != nullptr)
        {
            m_runnable->run();
        }
    }
    
    thread::~thread() {
    }

    const char* thread::get_name() const {
        return m_name;
    }

    unsigned long long thread::get_id() const {
        return m_thread_id;
    }

    void thread::set_name(const char* new_name) {
        ncopy(m_name, new_name, sizeof(m_name));
    }
    
    void thread::join() {
        m_thread.join();
    }

    bool thread::joinable() const {
        return m_thread.joinable();
    }

    thread_state::ethread_state thread::get_state() const {
        return m_state;
    }
}