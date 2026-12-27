#include <tc/internal/cpp/lang/utils/smooth_noise.hpp>

namespace tc
{
    static unsigned long mul32(unsigned long a, unsigned long b) {
        return (a * b) & 0xFFFFFFFFUL;
    }
    
    unsigned long hash1d(long x, unsigned long seed) {
        unsigned long hash = seed & 0xFFFFFFFFL;
        x &= 0xFFFFFFFFL;
        hash = mul32((hash ^ mul32(static_cast<unsigned long>(x) , 2472947UL )) , 92387523UL);
        hash = mul32((hash ^ (hash >> 7)) , 2934345UL);
        hash = mul32((hash ^ (hash >> 9)) , 9874555UL);
        hash = mul32((hash ^ (hash >> 3)) , 5324349UL);
        return hash & 0xFFFFFFFFL;
    }
    
    unsigned long hash2d(long x, long y, unsigned long seed) {
        unsigned long hash = seed & 0xFFFFFFFFL;
        x &= 0xFFFFFFFFL;
        y &= 0xFFFFFFFFL;
        hash = mul32((hash ^ mul32(static_cast<unsigned long>(x) , 2472947UL )) , 92387523UL);
        hash = mul32((hash ^ mul32(static_cast<unsigned long>(y) , 8340293UL )) , 72442347UL);
        hash = mul32((hash ^ (hash >> 7)) , 2934345UL);
        hash = mul32((hash ^ (hash >> 9)) , 9874555UL);
        hash = mul32((hash ^ (hash >> 3)) , 5324349UL);
        return hash & 0xFFFFFFFFL;
    }

    unsigned long hash3d(long x, long y, long z, unsigned long seed) {
        unsigned long hash = seed & 0xFFFFFFFFL;
        x &= 0xFFFFFFFFL;
        y &= 0xFFFFFFFFL;
        z &= 0xFFFFFFFFL;
        hash = mul32((hash ^ mul32(static_cast<unsigned long>(x) , 2472947UL )) , 92387523UL);
        hash = mul32((hash ^ mul32(static_cast<unsigned long>(y) , 8340293UL )) , 72442347UL);
        hash = mul32((hash ^ mul32(static_cast<unsigned long>(z) , 9482349UL )) , 42323423UL);
        hash = mul32((hash ^ (hash >> 7)) , 2934345UL);
        hash = mul32((hash ^ (hash >> 9)) , 9874555UL);
        hash = mul32((hash ^ (hash >> 3)) , 5324349UL);
        return hash & 0xFFFFFFFFUL;
    }
} // namespace tc
