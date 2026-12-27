#include <tc/internal/cpp/lang/io/file.hpp>
#include <tc/internal/cpp/lang/io/file_filter.hpp>
#include <tc/internal/cpp/lang/exceptions.hpp>
#include <tc/internal/cpp/lang/utils/objects.hpp>
#include <tc/internal/cpp/lang/math.hpp>
#include <tc/internal/io/filesystem.hpp>
#include <cstring>
#include <algorithm>
#include <cstdarg>
#include <iostream>
#include <utility>
#include <cassert>

namespace tc
{
namespace file_util
{
    static bool is_sep(char ch) {
        return (ch == '/') || (ch == '\\');
    }

    static bool is_letter(char ch) {
        return
            (ch >= 'a' && ch <= 'z')  ||
            (ch >= 'A' && ch <= 'Z');
    }

    static std::size_t is_root(const tc::string& s) {
        if (s.is_empty())
        {
            return 0;
        }
        std::size_t len = s.length();
        
        // for root /
        if (len > 0)
        {
            if (is_sep(s[0]))
            {
                return 1;
            }
        }
        
        // for root C:/
        if (len >= 3)
        {
            if (is_letter(s[0]) && s[1] == ':' && is_sep(s[2]))
            {
                return 3;
            }
        }
        
        // for root C:
        if (len >= 2)
        {
            if (is_letter(s[0]) && s[1] == ':')
            {
                return 2;
            }
        }
        return 0;
    }

    bool last_dotdot(tc::string& s, std::size_t i) {
        if (i == 0)
        {
            return false;
        }
        std::size_t seg_end = i;
        std::size_t seg_len = 0;

        while (i > 0 && !is_sep(s[i - 1])) --i;

        seg_len = seg_end - i;

        if (seg_len == 2)
        {
            return s.starts_with(i, "..");
        }

        return false;
    }

    tc::string& normalize(tc::string& s) {
        
        std::size_t len = s.length();

        if (len == 0)
        {
            return s;
        }

        std::size_t rp = 0;
        std::size_t wp = 0;
        std::size_t seg_start = 0;
        std::size_t seg_len   = 0;

        std::size_t min_pos = 0;

        // if root start 'C:'
        if (len >= 2 && is_letter(s[0]) && s[1] == ':')
        {
            s[wp++] = s[0];
            s[wp++] = ':'; 
            rp = 2;
            if (rp < len && is_sep(s[rp]))
            {
                s[wp++] = '/';
                rp++;
                while (rp < len && is_sep(s[rp])) ++rp;
            }
            min_pos = wp;
        }

        // if root start '/'
        else if (is_sep(s[0]))
        {
            s[wp++] = '/';
            while (rp < len && is_sep(s[rp])) ++rp;
            min_pos = wp;
        }

        std::cout << "min pos: " << min_pos << "\n";

        while (rp < len)
        {
            // skip all '/'
            while (rp < len && is_sep(s[rp]) ) ++rp;

            if (rp >= len)
            {
                break;
            }

            seg_start = rp;
            
            // идём, пока не встерится сепаратор. всё, что между - это названия каталога
            while (rp < len && !is_sep(s[rp]) ) ++rp;
            
            // длина названия каталога
            seg_len = rp - seg_start;
            
            // std::cout << s.sub_string(seg_start, rp).c_str() << "\n";

            if (seg_len == 1)
            {
                // если точка - значит каталог текущий, пропускаем
                if (s[seg_start] == '.')
                {
                    continue;
                }
            }

            if (seg_len == 2)
            {
                if (s.starts_with(seg_start, ".."))
                {
                    // если указатель записи больше минимальной позиции, куда можно записывать и предыдущий сегмент не '..'
                    if (wp > min_pos && !last_dotdot(s, wp))
                    {
                        std::size_t i = wp;
                        // идём назад, пока не втретится сепаратор - начала предыдущего сегмента, который пропускается
                        while (i > 0 && !is_sep(s[i - 1])) --i;
                        wp =
                            (i <= min_pos) ? min_pos : i - 1;
                    }
                    // если минимальная позиция равна нулю, значит нужно сохранить '..' поскольку нет контекста, куда идти назад
                    else if (min_pos == 0)
                    {
                        if (wp > 0)
                        {
                            s[wp++] = '/';
                        }
                        s[wp++] = '.';
                        s[wp++] = '.';
                    }
                    continue;
                }
            }

            if (wp > min_pos && !is_sep(s[wp - 1]))
            {
                s[wp++] = '/';
            }

            for (std::size_t i = 0; i < seg_len; ++i)
            {
                s[wp++] = s[seg_start + i];
            }

        }

        if (wp == 0)
        {
            s.set_length(1);
            s[0] = '.';
        }
        else
        {
            s.set_length(wp);
        }

        return s;
    }

    tc::string normalized(const tc::string& path, tca::allocator* alloc) {
        tc::string new_path(path.c_str(), alloc);
        normalize(new_path);
        return new_path;
    }

} //namespace file_util
} //namespace tc

namespace tc
{

    file::file(tca::allocator* alloc) :
        m_path(alloc)
    {
    }

    file::file(const char* path, tca::allocator* alloc) :
        file(alloc)
    {
        std::size_t len
            = std::strlen(path);
        
        m_path.set_length(len);
        
        std::memcpy(m_path.c_str(), path, len);
    }

    file::file(const tc::string& path, tca::allocator* alloc) :
        file(path.c_str(), alloc)
    {
    }
    
    file::file(const file& f) :
        m_path(f.m_path)    
    {
    }
    
    file::file(file&& f) :
        m_path(std::move(f.m_path))
    {
    }
    
    file& file::operator= (const file& f) {
        if (&f != this)
        {
            m_path = f.m_path;
        }
        return *this;
    }
    
    file& file::operator= (file&& f) {
        if (&f != this)
        {
            m_path = std::move(f.m_path);
        }
        return *this;
    }
    
    file::~file() {
        
    }
    
    bool file::is_file() const {
        if (m_path.is_empty())
            return false;
        return filesystem::is_file(m_path.c_str());
    }

    bool file::exists() const {
        if (m_path.is_empty())
            return filesystem::exists(".");
        return filesystem::exists(m_path.c_str());
    }

    bool file::is_dir() const {
        if (m_path.is_empty())
            return filesystem::is_dir(".");
        return filesystem::is_dir(m_path.c_str());
    }

    bool file::mkdir() {
        if (m_path.is_empty())
            return true;
        return filesystem::mkdir(m_path.c_str());
    }

    bool file::mkdirs() {
        if (m_path.is_empty())
            return true;
        return filesystem::mkdirs(m_path.c_str());
    }

    std::uintmax_t file::length() const {
        return filesystem::length(m_path.c_str());
    }

    timepoint file::last_modified() const {
        return filesystem::last_modified(m_path.c_str());
    }

    bool file::set_last_modified(uint64_t ms) {
        return filesystem::set_last_modified(m_path.c_str(), ms);   
    }

    bool file::is_absolute_path() const {
        return filesystem::is_absolute(m_path.c_str());
    }

    bool file::create_new_file() {
        return filesystem::create_new_file(m_path.c_str());
    }

    bool file::remove() {
        return filesystem::remove(m_path.c_str());
    }

    bool file::rename_to(const char* new_name) {
        return filesystem::rename_to(m_path.c_str(), new_name);
    }

    bool file::can_execute() const {
        return filesystem::can_execute(m_path.c_str());
    }

    bool file::can_read() const {
        return filesystem::can_read(m_path.c_str());
    }

    bool file::can_write() const {
        return filesystem::can_write(m_path.c_str());
    }

    bool file::set_executable(bool on_off) {
        return filesystem::set_executable(m_path.c_str(), on_off);
    }

    bool file::set_readable(bool on_off) {
        return filesystem::set_readable(m_path.c_str(), on_off);
    }

    bool file::set_writable(bool on_off) {
        return filesystem::set_writable(m_path.c_str(), on_off);
    }

    const char* file::c_str() const {
        return m_path.c_str();
    }

    tc::string file::get_name(tca::allocator* alloc) const {
        std::size_t i = m_path.length();

        std::size_t start_idx = 0;
        while (i > 0)
        {
            --i;
            if (filesystem::is_separator(m_path[i]))
            {
                start_idx = i + 1;
                break;
            }
        }

        return m_path.sub_string(start_idx, m_path.length(), alloc);
    }

    file file::normalized() const {
        tc::file tmp = *this;
        file_util::normalize(tmp.m_path);
        return tmp;
    }

    array<file> file::list_files(const file_filter& filter, tca::allocator* alloc) const {
        const char* path = !m_path.is_empty() ? m_path.c_str() : ".";

        std::size_t count_files = filesystem::count_files_in_directory(path, filter);
        
        array<file> files(count_files, alloc);

        directory_iterator begin(path);
        directory_iterator end;

        std::size_t i = 0;
        while (begin != end) {
            
            directory_entry entry   = *begin;
            std::size_t path_length = std::strlen(entry.get_name());
            
            if (filter.apply(entry.get_name(), path_length))
            {
                files[i++] = file(entry.get_name(), alloc);
            }
            
            ++begin;
        }

        return array<file>(std::move(files));
    }

    /*static*/ file file::runtime_path(tca::allocator* alloc) {
        char buf[filesystem::MAX_LENGTH_PATH];
        filesystem::runtime_path(buf, sizeof(buf));
        return file(buf, alloc);
    }

    /*static*/ char file::path_separator() {
    #ifdef JSTD_OS_WINDOWS
        return '\\';
    #else
        return '/';
    #endif
    }

    file file::get_parent(tca::allocator* alloc) const {
        file tmp(alloc);
        tmp.m_path = file_util::normalized(m_path, alloc);

        tc::string& path    = tmp.m_path;
        std::size_t len     = path.length();
        std::size_t i       = len;
        std::size_t min_i   = file_util::is_root(path);

        // std::cout << "root size: " << min_i << "\n";

        if (len == 1 && path[0] == '.')
        {
            path = string("..", alloc);
            return tmp;
        }

        while (i > min_i && !file_util::is_sep(path[i - 1])) --i;
        if (i > 0)
        {
            --i;
            path.set_length(i < min_i ? min_i : i);
        }
        else
        {
            path = string(".", alloc);
        }

        return tmp;
    }

    std::size_t file::hashcode() const {
        return m_path.hashcode();
    }

    bool file::equals(const file& f) const {
        return m_path.equals(f.m_path);
    }
}