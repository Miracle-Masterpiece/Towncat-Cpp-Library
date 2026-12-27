#include <tc/internal/cpp/lang/utils/date.hpp>
#include <tc/internal/cpp/lang/exceptions.hpp>
#include <cstring>
#include <utility>
#include <cerrno>

namespace tc
{

    bool get_local_time(const std::time_t* time, std::tm* localtime) {
        JSTD_WIN_CODE
        (
            return localtime_s(localtime, time) == 0;
        )
        JSTD_UNIX_CODE
        (
            return localtime_r(time, localtime) != nullptr;
        )
    }

    date::date(int day, int month, int year, int second, int minute, int hour) {
        std::memset(&m_localTime, 0, sizeof(m_localTime));
         
        day     = (day     == 0) ? 1       : day;
        month   = (month   == 0) ? 1       : month;
        year    = (year    == 0) ? 1900    : year;
        m_localTime.tm_year    = year - 1900;
        m_localTime.tm_mon     = month - 1;
        m_localTime.tm_mday    = day;
        m_localTime.tm_sec     = second;
        m_localTime.tm_min     = minute;
        m_localTime.tm_hour    = hour;
        m_localTime.tm_isdst   = -1;

        m_time = mktime(&m_localTime);
    }

    date::date(std::time_t date){
        set_time(date);
    }

    tc::string date::to_string(tca::allocator* alloc) const {
        char buf[128];    
        strftime(buf, sizeof(buf), "%d.%m.%Y %H:%M:%S", &m_localTime);
        return tc::string(buf, alloc);
    }

    /*static*/ date date::now() {
        std::time_t current;
        std::time(&current);
        return date(current);
    }

    /*static*/ date date::of_seconds(timepoint sec) {
        return date(static_cast<std::time_t>(sec));
    }

    /*static*/ date date::of_milliseconds(timepoint ms) {
        return of_seconds(ms / 1000);
    }

    bool date::equals(const date& date) const {
        return m_time == date.m_time;
    }

    std::size_t date::hashcode() const {
        return static_cast<std::size_t>(m_time);
    }
    
    int date::compare_to(const date& date) const {
        if (m_time < date.m_time) return -1;
        if (m_time > date.m_time) return  1;
        return 0;
    }

    bool date::operator== (const date& date) const {
        return equals(date);
    }

    bool date::operator!= (const date& date) const {
        return !equals(date);
    }
    
    bool date::operator> (const date& date) const {
        return compare_to(date) > 0;
    }
    
    bool date::operator< (const date& date) const {
        return compare_to(date) < 0;
    }

    bool date::operator>= (const date& date) const {
        return compare_to(date) >= 0;
    }
    
    bool date::operator<= (const date& date) const {
        return compare_to(date) <= 0;
    }

    void date::set_time(std::time_t date) {
        m_time            = date;
        if (!get_local_time(&m_time, &m_localTime))
            throw_except<runtime_exception>(std::strerror(errno));
    }

    std::time_t date::get_time() const {
        return m_time;
    }

    int date::get_day() const {
        return m_localTime.tm_mday;
    }

    int date::get_month() const {
        return m_localTime.tm_mon + 1;
    }

    int date::get_year() const {
        return m_localTime.tm_year + 1900;
    }
    
    int date::get_hour() const {
        return m_localTime.tm_hour;
    }
    
    int date::get_minute() const {
        return m_localTime.tm_min;
    }
    
    int date::get_second() const {
        return m_localTime.tm_sec;
    }

    int date::get_week() const {
        return m_localTime.tm_wday;
    }

}// namespace jstd