#include <tc/internal/cpp/lang/compress/decompressor.hpp>
#include <utility>

namespace tc
{

    decompressor::decompressor() :
        input(nullptr),
        input_size(0),
        finished(false)
    {
    }

    decompressor::decompressor(decompressor&& other) :
        input(other.input),
        input_size(other.input_size),
        finished(other.finished)
    {
        other.input         = nullptr;
        other.input_size    = 0;
        other.finished      = false;
    }
        
    decompressor& decompressor::operator=(decompressor&& other) {
        if (&other != this)
        {
            std::swap(input,        other.input);
            std::swap(input_size,   other.input_size);
            std::swap(finished,     other.finished);
        }
        return *this;
    }
        
    void decompressor::finish() {
        finished = true;
    }

    bool decompressor::is_finished() const {
        return finished;
    }
    
    void decompressor::set_input(const char* in, std::size_t length) {
        input       = in;
        input_size  = length;
        finished    = false;
    }
    
    decompressor::~decompressor() {

    }
}
