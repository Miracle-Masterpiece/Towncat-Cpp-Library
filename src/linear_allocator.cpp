#include <tc/internal/allocators/linear_allocator.hpp>
#include <tc/internal/allocators/helpers.hpp>
#include <exception>
#include <cstdio>
#include <cstddef>

namespace tca
{

    linear_allocator::linear_allocator() : 
        allocator(nullptr),
        m_buffer(nullptr),
        m_capacity(0),
        m_offset(0)
    {
    }

    linear_allocator::linear_allocator(void* baseBuffer, std::size_t capacity) : 
        allocator(nullptr),
        m_buffer(baseBuffer), 
        m_capacity(capacity), 
        m_offset(0)
    {
    }

    linear_allocator::linear_allocator(std::size_t capacity, base_allocator* baseAllocator) : 
        allocator(baseAllocator), 
        m_buffer(nullptr), 
        m_capacity(capacity),
        m_offset(0)
    {
        m_buffer = m_parent->allocate_align(capacity, alignof(std::max_align_t));
    }

    linear_allocator::linear_allocator(linear_allocator&& alloc) : 
        allocator(std::move(alloc)), 
        m_buffer(alloc.m_buffer), 
        m_capacity(alloc.m_capacity), 
        m_offset(alloc.m_offset)
    {
        alloc.m_buffer   = nullptr;
        alloc.m_capacity = 0;
        alloc.m_offset   = 0;
    }
    
    linear_allocator& linear_allocator::operator= (linear_allocator&& alloc) {
        if (&alloc != this) {
            if (m_parent != nullptr)
                m_parent->deallocate(m_buffer, m_capacity);
    
            base_allocator::operator=(std::move(alloc));

            m_buffer     = alloc.m_buffer;
            m_capacity   = alloc.m_capacity;
            m_offset     = alloc.m_offset;
            alloc.m_buffer   = nullptr;
            alloc.m_capacity = 0;
            alloc.m_offset   = 0;

        }
        return *this;
    }

    linear_allocator::~linear_allocator() {
        if (m_parent != nullptr)
            m_parent->deallocate(m_buffer, m_capacity);
    }
    
    void* linear_allocator::allocate(std::size_t sz) {
        if ((m_offset + sz > m_capacity) || m_buffer == nullptr){
            return nullptr;
        }
        char* buf = ((char*) m_buffer) + m_offset;
        m_offset += sz;
        return (void*) buf;
    }

    void* linear_allocator::allocate_align(std::size_t sz, std::size_t align) {
        std::size_t off = align_up(m_offset, align);
        if ((m_offset + off + sz > m_capacity) || m_buffer == nullptr)
            return nullptr;
        m_offset += off;
        char* buf = ((char*) m_buffer) + m_offset;
        m_offset += sz;
        return (void*) buf;
    }
    
    void linear_allocator::deallocate(void*) {
    
    }

    int linear_allocator::to_string(char buf[], std::size_t buf_size) const {
        return snprintf(buf, buf_size, "[size %zu, offset %zu, free %zu]", m_capacity, m_offset, m_capacity - m_offset);
    }

    void linear_allocator::print() const {
        char strbuf[128];
        to_string(strbuf, sizeof(strbuf));
        std::printf("%s\n", strbuf);
    }
}