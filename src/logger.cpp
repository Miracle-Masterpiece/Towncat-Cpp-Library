
#include <tc/internal/cpp/lang/logging/logger.hpp>
#include <tc/internal/cpp/lang/utils/date.hpp>
#include <tc/internal/cpp/lang/utils/objects.hpp>
#include <tc/internal/cpp/lang/io/ostream.hpp>
#include <tc/internal/cpp/lang/system.hpp>
#include <tc/internal/cpp/lang/exceptions.hpp>
#include <cassert>

namespace tc
{
namespace log
{
    logger::logger(tca::allocator* alloc) :
        m_out(nullptr),
        m_buffer(alloc)
    {
    }

    logger::logger(ostream* out, tca::allocator* alloc) :
        m_out(out),
        m_buffer(alloc)
    {
        JSTD_DEBUG_CODE(check_non_null(out));
    }
    
    logger::logger(logger&& l) :
        m_out(l.m_out),
        m_buffer(std::move(l.m_buffer))
    {
        l.m_out = nullptr;
    }
    
    logger& logger::operator= (logger&& l) {
        if (&l != this)
        {
            std::swap(m_out,    l.m_out);
            std::swap(m_buffer, l.m_buffer);
        }
        return *this;
    }
    
    logger::~logger() {

    }

    void logger::message(level::elevel lvl, const char* msg) {
        JSTD_DEBUG_CODE
        (
            check_non_null(msg)
        );

        const char* level_str = nullptr;

        switch (lvl)
        {
            case level::info:    level_str = "[INFO]";
                break;
            case level::warning: level_str = "[WARNING]";
                break;
            case level::errror:  level_str = "[ERROR]";
                break;
            case level::except:  level_str = "[EXCEPT]";
                break;
            default:
                level_str = "[UNDEFINED]";
        }

        tca::allocator* alloc = m_buffer.get_allocator();
        tc::string strdate = date::now().to_string(alloc);
        
        m_buffer.clear();
        m_buffer
        .append(level_str)
        .append(' ')
        .append('(')
        .append(strdate)
        .append(')')
        .append(' ')
        .append(msg)
        .append('\n');
        
        if (m_out == nullptr)
        {
            system::tsprintf("%s", m_buffer.c_str());
        }
        else
        {
            try {
                m_out->write(m_buffer.c_str(), m_buffer.length());
            } catch (const io_exception& e) {
                system::tsprintf("%s\n", e.cause());
                e.print_stack_trace();
            }
        }

    }

    void logger::warn(const char* msg) {
        message(level::warning, msg);
    }

    void logger::info(const char* msg) {
        message(level::info, msg);
    }
    
    void logger::error(const char* msg) {
        message(level::errror, msg);
    }

    void logger::except(const throwable& t) {
        message(level::except, t.cause());
    }

} //namespace log
} //namespace tc