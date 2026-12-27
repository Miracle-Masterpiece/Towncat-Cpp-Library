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
        return allocate_align(sz, alignof(std::max_align_t));
    }

    void* linear_allocator::allocate_align(std::size_t sz, std::size_t align) {
        std::uintptr_t base_addr = reinterpret_cast<std::uintptr_t>(m_buffer);
        std::uintptr_t addr = base_addr + m_offset;

        std::size_t pad = static_cast<std::size_t>(
            calc_padding_for(addr, static_cast<std::uintptr_t>(align))
        );
        
        std::size_t rem = m_capacity - m_offset;
        if (pad > rem || sz > rem - pad)
        {
            return nullptr;
        }

        void* user_ptr = static_cast<char*>(m_buffer) + m_offset + pad;
        TC_ALIGN_ASSERT(user_ptr, align);

        m_offset += sz + pad;

        return user_ptr;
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