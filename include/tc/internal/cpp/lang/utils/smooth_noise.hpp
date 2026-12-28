#ifndef JSTD_CPP_LANG_UTILS_SMOOTH_NOISE_H
#define JSTD_CPP_LANG_UTILS_SMOOTH_NOISE_H

#include <tc/internal/cpp/lang/math.hpp>
#include <tc/internal/cpp/lang/utils/cond_compile.hpp>
#include <tc/internal/cpp/lang/exceptions.hpp>

namespace tc
{
    /**
     * Computes a 1D hash value from an integer coordinate and a seed.
     * Produces a deterministic pseudo-random 32-bit value for the given input.
     * The same (x, seed) pair always yields the same result.
     *
     * @param x
     *      Integer coordinate to hash.
     * 
     * @param seed
     *      Seed value used to vary the hash output.
     * 
     * @return
     *      A 32-bit pseudo-random hash value.
     */
    unsigned long hash1d(long x, unsigned long seed);
    
    /**
     * Computes a 2D hash value from a pair of integer coordinates and a seed.
     * Produces a deterministic pseudo-random 32-bit value for the given input.
     * The same (x, y, seed) triple always yields the same result.
     *
     * @param x
     *      X integer coordinate to hash.
     * 
     * @param y
     *      Y integer coordinate to hash.
     * 
     * @param seed
     *      Seed value used to vary the hash output.
     * 
     * @return
     *      A 32-bit pseudo-random hash value.
     */
    unsigned long hash2d(long x, long y, unsigned long seed);
    
    /**
     * Computes a 3D hash value from a triple of integer coordinates and a seed.
     * Produces a deterministic pseudo-random 32-bit value for the given input.
     * The same (x, y, z, seed) tuple always yields the same result.
     *
     * @param x
     *      X integer coordinate to hash.
     * 
     * @param y
     *      Y integer coordinate to hash.
     * 
     * @param z
     *      Z integer coordinate to hash.
     * 
     * @param seed
     *      Seed value used to vary the hash output.
     * 
     * @return
     *      A 32-bit pseudo-random hash value.
     */
    unsigned long hash3d(long x, long y, long z, unsigned long seed);

template<typename T>
class smooth_noise {
    /**
     * 
     */
    unsigned long m_seed;
    
    /**
     * 
     */
    T (*m_smooth_func) (T x);
public:
    /**
     * 
     */
    smooth_noise(unsigned long seed) :
        smooth_noise(seed, no_smooth)
    {
    }
    
    /**
     * 
     */
    smooth_noise(unsigned long seed, T (*smooth_func)(T x)) :
        m_seed(seed),
        m_smooth_func(smooth_func)
    {
    }
    
    /**
     * Returns the 1D noise value at point (x) using a single octave.
     *
     * @param x
     *      X coordinate of the point.
     * 
     * @return
     *      Noise value in the range [-1, 1].
     */
    T get1(const T& x) const;
    
    /**
     * Returns the 1D noise value at point (x) using the specified number of octaves.
     *
     * @param x
     *      X coordinate of the point.
     * 
     * @param octaves
     *      Number of octaves. Must be greater than zero.
     * 
     * @return
     *      Noise value in the range [-1, 1].
     * 
     * @throws illegal_argument_exception (In debug builds)
     *      If octaves is not greater than zero.
     */
    T get1(const T& x, int octaves) const;
    
    /**
     * Returns the 1D noise value at point (x) using the specified number of octaves
     * with custom frequency and amplitude scaling between octaves.
     *
     * @param x
     *      X coordinate of the point.
     * 
     * @param octaves
     *      Number of octaves. Must be greater than zero.
     * 
     * @param lacunarity
     *      Frequency multiplier applied on each subsequent octave.
     * 
     * @param persistence
     *      Amplitude multiplier applied on each subsequent octave.
     * 
     * @return
     *      Noise value in the range [-1, 1].
     * 
     * @throws illegal_argument_exception (In debug builds)
     *      If octaves is not greater than zero.
     */
    T get1(
        const T& x,
        int octaves,
        const T& lacunarity,
        const T& persistence
    ) const;

    /**
     * Returns the 2D noise value at point (x, y) using a single octave.
     *
     * @param x
     *      X coordinate of the point.
     * 
     * @param y
     *      Y coordinate of the point.
     * 
     * @return
     *      Noise value in the range [-1, 1].
     */
    T get2(const T& x, const T& y) const;

    /**
     * Returns the 2D noise value at point (x, y) using the specified number of octaves.
     *
     * @param x
     *      X coordinate of the point.
     * 
     * @param y
     *      Y coordinate of the point.
     * 
     * @param octaves
     *      Number of octaves. Must be greater than zero.
     * 
     * @return
     *      Noise value in the range [-1, 1].
     * 
     * @throws illegal_argument_exception (In debug builds)
     *      If octaves is not greater than zero.
     */
    T get2(const T& x, const T& y, int octaves) const;
    
    /**
     * Returns the 2D noise value at point (x, y) using the specified number of octaves
     * with custom frequency and amplitude scaling between octaves.
     *
     * @param x
     *      X coordinate of the point.
     * 
     * @param y
     *      Y coordinate of the point.
     * 
     * @param octaves
     *      Number of octaves. Must be greater than zero.
     * 
     * @param lacunarity
     *      Frequency multiplier applied on each subsequent octave.
     * 
     * @param persistence
     *      Amplitude multiplier applied on each subsequent octave.
     * 
     * @return
     *      Noise value in the range [-1, 1].
     * 
     * @throws illegal_argument_exception (In debug builds)
     *      If octaves is not greater than zero.
     */
    T get2(
        const T& x,
        const T& y,
        int octaves,
        const T& lacunarity,
        const T& persistence
    ) const;

    /**
     * Returns the 3D noise value at point (x, y, z) using a single octave.
     *
     * @param x
     *      X coordinate of the point.
     * 
     * @param y
     *      Y coordinate of the point.
     * 
     * @param z
     *      Z coordinate of the point.
     * 
     * @return
     *      Noise value in the range [-1, 1].
     */
    T get3(const T& x, const T& y, const T& z) const;
    
    /**
     * Returns the 3D noise value at point (x, y, z) using the specified number of octaves.
     *
     * @param x
     *      X coordinate of the point.
     * 
     * @param y
     *      Y coordinate of the point.
     * 
     * @param z
     *      Z coordinate of the point.
     * 
     * @param octaves
     *      Number of octaves. Must be greater than zero.
     * 
     * @return
     *      Noise value in the range [-1, 1].
     * 
     * @throws illegal_argument_exception (In debug builds)
     *      If octaves is not greater than zero.
     */
    T get3(const T& x, const T& y, const T& z, int octaves) const;
    
    /**
     * Returns the 3D noise value at point (x, y, z) using the specified number of octaves
     * with custom frequency and amplitude scaling between octaves.
     *
     * @param x
     *      X coordinate of the point.
     * 
     * @param y
     *      Y coordinate of the point.
     * 
     * @param z
     *      Z coordinate of the point.
     * 
     * @param octaves
     *      Number of octaves. Must be greater than zero.
     * 
     * @param lacunarity
     *      Frequency multiplier applied on each subsequent octave.
     * 
     * @param persistence
     *      Amplitude multiplier applied on each subsequent octave.
     * 
     * @return
     *      Noise value in the range [-1, 1].
     * 
     * @throws illegal_argument_exception (In debug builds)
     *      If octaves is not greater than zero.
     */
    T get3(
        const T& x,
        const T& y,
        const T& z,
        int octaves,
        const T& lacunarity,
        const T& persistence
    ) const;

    /**
     * Default smoothing function that leaves the input value unchanged.
     *
     * @param x
     *      Input value in the range [0, 1].
     * 
     * @return
     *      The same value x.
     */
    static T no_smooth(const T& x) {
        return x;
    }
private:
    /**
     * 
     */
    T at(long x, long y) const;
    
    /**
     * 
     */
    T at(long x, long y, long z) const;
};

    template<typename T>
    T smooth_noise<T>::get1(const T& x) const {
        using tc::math::floor;
        using tc::math::lerp;
        
        T fx = floor(x);
        T lx = x - fx;
        
        long ceil_x = static_cast<long>(fx);
        
        T a = at(ceil_x,        ceil_x);
        T b = at(ceil_x + 1,    ceil_x);

        return lerp(a, b, m_smooth_func(lx));
    }
    
    template<typename T>
    T smooth_noise<T>::get1(const T& x, int octaves) const {
        return get1(x, octaves, T(0.5), T(2));
    }
    
    template<typename T>
    T smooth_noise<T>::get1(
        const T& x,
        int octaves,
        const T& lacunarity,
        const T& persistence
    ) const {
        JSTD_DEBUG_CODE
        (
            if (octaves <= 0) throw_except<illegal_argument_exception>("'octaves' %i is illegal value", octaves);    
        )
        
        T accum = 0;
        T freeq = 1;
        T ampl  = 1;
        T r = 0;
        int octave_count = 0;
        while (octaves--)
        {
            unsigned long hash = hash1d(octave_count++, m_seed);
            T xo = static_cast<T>((hash >> 0)  & 0xffffUL) / static_cast<T>(100000UL);
            accum += get1((x + xo) * freeq) * ampl;
            r       += ampl;
            freeq   *= lacunarity;
            ampl    *= persistence;
        }
        return accum / r;
    }

    template<typename T>
    T smooth_noise<T>::get2(const T& x, const T& y) const {

        using tc::math::floor;
        using tc::math::lerp;
        
        T fx = floor(x);
        T fy = floor(y);
        T lx = x - fx;
        T ly = y - fy;
        
        long ceil_x = static_cast<long>(fx);
        long ceil_y = static_cast<long>(fy);
        
        T a = at(ceil_x,        ceil_y);
        T b = at(ceil_x + 1,    ceil_y);
        T c = at(ceil_x,        ceil_y + 1);
        T d = at(ceil_x + 1,    ceil_y + 1);

        T i = lerp(a, b, m_smooth_func(lx));
        T j = lerp(c, d, m_smooth_func(lx));
        T k = lerp(i, j, m_smooth_func(ly));
        
        return k;
    }

    template<typename T>
    T smooth_noise<T>::get2(const T& x, const T& y, int octaves) const {
        return get2(x, y, octaves, T(2), T(0.5));
    }

    template<typename T>
    T smooth_noise<T>::get2(
        const T& x,
        const T& y,
        int octaves,
        const T& lacunarity,
        const T& persistence
    ) const {
        JSTD_DEBUG_CODE
        (
            if (octaves <= 0) throw_except<illegal_argument_exception>("'octaves' %i is illegal value", octaves);    
        )
        
        T accum = 0;
        T freeq = 1;
        T ampl  = 1;
        T r = 0;
        int octave_count = 0;
        while (octaves--)
        {
            unsigned long hash = hash1d(octave_count++, m_seed);
            T xo = static_cast<T>((hash >> 0)  & 0xffffUL) / static_cast<T>(100000UL);
            T yo = static_cast<T>((hash >> 8)  & 0xffffUL) / static_cast<T>(100000UL);
            accum += get2((x + xo) * freeq, (y + yo) * freeq) * ampl;
            r       += ampl;
            freeq   *= lacunarity;
            ampl    *= persistence;
        }
        return accum / r;
    }

    template<typename T>
    T smooth_noise<T>::get3(const T& x, const T& y, const T& z) const {
        using tc::math::floor;
        using tc::math::lerp;
        
        T fx = floor(x);
        T fy = floor(y);
        T fz = floor(z);
        
        T lx = x - fx;
        T ly = y - fy;
        T lz = z - fz;
        
        long ceil_x = static_cast<long>(fx);
        long ceil_y = static_cast<long>(fy);
        long ceil_z = static_cast<long>(fz);
        
        T a0 = at(ceil_x,        ceil_y,     ceil_z);
        T b0 = at(ceil_x + 1,    ceil_y,     ceil_z);
        T c0 = at(ceil_x,        ceil_y + 1, ceil_z);
        T d0 = at(ceil_x + 1,    ceil_y + 1, ceil_z);
        
        T a1 = at(ceil_x,        ceil_y,     ceil_z + 1);
        T b1 = at(ceil_x + 1,    ceil_y,     ceil_z + 1);
        T c1 = at(ceil_x,        ceil_y + 1, ceil_z + 1);
        T d1 = at(ceil_x + 1,    ceil_y + 1, ceil_z + 1);

        const T lx_curved = m_smooth_func(lx);
        const T ly_curved = m_smooth_func(ly);
        const T lz_curved = m_smooth_func(lz);

        T t0;
        {
            T i = lerp(a0, b0,  lx_curved);
            T j = lerp(c0, d0,  lx_curved);
            t0  = lerp(i, j,    ly_curved);
        }

        T t1;
        {
            T i = lerp(a1, b1,  lx_curved);
            T j = lerp(c1, d1,  lx_curved);
            t1  = lerp(i, j,    ly_curved);
        }

        T r = lerp(t0, t1, lz_curved);

        return r;
    }
    
    template<typename T>
    T smooth_noise<T>::get3(
        const T& x,
        const T& y,
        const T& z,
        int octaves,
        const T& lacunarity,
        const T& persistence
    ) const {
        JSTD_DEBUG_CODE
        (
            if (octaves <= 0) throw_except<illegal_argument_exception>("'octaves' %i is illegal value", octaves);    
        )
        
        T accum = 0;
        T freeq = 1;
        T ampl  = 1;
        T r = 0;
        int octave_count  = 0;
        while (octaves--)
        {
            unsigned long hash = hash1d(octave_count++, m_seed);
            T xo = static_cast<T>((hash >> 0)  & 0xffffUL) / static_cast<T>(100000UL);
            T yo = static_cast<T>((hash >> 8)  & 0xffffUL) / static_cast<T>(100000UL);
            T zo = static_cast<T>((hash >> 16) & 0xffffUL) / static_cast<T>(100000UL);
            accum += get3((x + xo) * freeq, (y + yo) * freeq, (z + zo) * freeq) * ampl;
            r       += ampl;
            freeq   *= lacunarity;
            ampl    *= persistence;
        }
        return accum / r;
    }

    template<typename T>
    T smooth_noise<T>::get3(const T& x, const T& y, const T& z, int octaves) const {
        return get3(x, y, z, octaves, T(0.5), T(2));
    }

    template<typename T>
    T smooth_noise<T>::at(long x, long y) const {
        unsigned long h = hash2d(x, y, m_seed);
        return (
            static_cast<T>(h % 65536UL) - static_cast<T>(32768.0)
        ) / static_cast<T>(32768.0);
    }
    
    template<typename T>
    T smooth_noise<T>::at(long x, long y, long z) const {
        unsigned long h = hash3d(x, y, z, m_seed);
        return (
            static_cast<T>(h % 65536UL) - static_cast<T>(32768.0)
        ) / static_cast<T>(32768.0);
    }
} //namespace tc

#include <tc/math/vec1.hpp>
#include <tc/math/vec2.hpp>
#include <tc/math/vec3.hpp>

namespace tc
{

template<typename T>
class perlin_noise {
    unsigned long m_seed;
public:
    /**
     * Perlin (gradient) noise generator.
     * Produces smoother and more isotropic results than value noise, at the cost
     * of being somewhat slower. Supports 1D, 2D and 3D sampling, with optional
     * multi-octave fBm accumulation.
     *
     * @param seed
     *      Seed value. The same seed always produces the same noise field.
     */
    perlin_noise(unsigned long seed) :
        m_seed(seed)
    {
    }

    /**
     * Returns the 1D Perlin noise value at point x using a single octave.
     *
     * @param x
     *      Coordinate of the point.
     * 
     * @return
     *      Noise value, approximately in the range [-1, 1].
     */
    T get1(const T& x) const;
    
    /**
     * Returns the 1D Perlin noise value at point x using the specified number of octaves.
     * Uses a lacunarity of 0.5 and a persistence of 2.
     *
     * @param x
     *      Coordinate of the point.
     * 
     * @param octaves
     *      Number of octaves. Must be greater than zero.
     * 
     * @return
     *      Noise value, approximately in the range [-1, 1].
     * 
     * @throws illegal_argument_exception (In debug builds)
     *      If octaves is not greater than zero.
     */
    T get1(const T& x, int octaves) const;
    
    /**
     * Returns the 1D Perlin noise value at point x using the specified number of octaves
     * with custom frequency and amplitude scaling between octaves.
     *
     * @param x
     *      Coordinate of the point.
     * 
     * @param octaves
     *      Number of octaves. Must be greater than zero.
     * 
     * @param lacunarity
     *      Frequency multiplier applied on each subsequent octave.
     * 
     * @param persistence
     *      Amplitude multiplier applied on each subsequent octave.
     * 
     * @return
     *      Noise value, approximately in the range [-1, 1].
     * 
     * @throws illegal_argument_exception (In debug builds)
     *      If octaves is not greater than zero.
     */
    T get1(
        const T& x,
        int octaves,
        const T& lacunarity,
        const T& persistence
    ) const;

    /**
     * Returns the 2D Perlin noise value at point (x, y) using a single octave.
     *
     * @param x
     *      X coordinate of the point.
     * 
     * @param y
     *      Y coordinate of the point.
     * 
     * @return
     *      Noise value, approximately in the range [-1, 1].
     */
    T get2(const T& x, const T& y) const;
    
    /**
     * Returns the 2D Perlin noise value at point (x, y) using the specified number of octaves.
     * Uses a lacunarity of 0.5 and a persistence of 2.
     *
     * @param x
     *      X coordinate of the point.
     * 
     * @param y
     *      Y coordinate of the point.
     * 
     * @param octaves
     *      Number of octaves. Must be greater than zero.
     * 
     * @return
     *      Noise value, approximately in the range [-1, 1].
     * 
     * @throws illegal_argument_exception (In debug builds)
     *      If octaves is not greater than zero.
     */
    T get2(const T& x, const T& y, int octaves) const;
    
    /**
     * Returns the 2D Perlin noise value at point (x, y) using the specified number of octaves
     * with custom frequency and amplitude scaling between octaves.
     *
     * @param x
     *      X coordinate of the point.
     * 
     * @param y
     *      Y coordinate of the point.
     * 
     * @param octaves
     *      Number of octaves. Must be greater than zero.
     * 
     * @param lacunarity
     *      Frequency multiplier applied on each subsequent octave.
     * 
     * @param persistence
     *      Amplitude multiplier applied on each subsequent octave.
     * 
     * @return
     *      Noise value, approximately in the range [-1, 1].
     * 
     * @throws illegal_argument_exception (In debug builds)
     *      If octaves is not greater than zero.
     */
    T get2(
        const T& x,
        const T& y,
        int octaves,
        const T& lacunarity,
        const T& persistence
    ) const;

    /**
     * Returns the 3D Perlin noise value at point (x, y, z) using a single octave.
     *
     * @param x
     *      X coordinate of the point.
     * 
     * @param y
     *      Y coordinate of the point.
     * 
     * @param z
     *      Z coordinate of the point.
     * 
     * @return
     *      Noise value, approximately in the range [-1, 1].
     */
    T get3(const T& x, const T& y, const T& z) const;
    
    /**
     * Returns the 3D Perlin noise value at point (x, y, z) using the specified number of octaves.
     * Uses a lacunarity of 0.5 and a persistence of 2.
     *
     * @param x
     *      X coordinate of the point.
     * 
     * @param y
     *      Y coordinate of the point.
     * 
     * @param z
     *      Z coordinate of the point.
     * 
     * @param octaves
     *      Number of octaves. Must be greater than zero.
     * 
     * @return
     *      Noise value, approximately in the range [-1, 1].
     * 
     * @throws illegal_argument_exception (In debug builds)
     *      If octaves is not greater than zero.
     */
    T get3(const T& x, const T& y, const T& z, int octaves) const;

    /**
     * Returns the 3D Perlin noise value at point (x, y, z) using the specified number of octaves
     * with custom frequency and amplitude scaling between octaves.
     *
     * @param x
     *      X coordinate of the point.
     * 
     * @param y
     *      Y coordinate of the point.
     * 
     * @param z
     *      Z coordinate of the point.
     * 
     * @param octaves
     *      Number of octaves. Must be greater than zero.
     * 
     * @param lacunarity
     *      Frequency multiplier applied on each subsequent octave.
     * 
     * @param persistence
     *      Amplitude multiplier applied on each subsequent octave.
     * 
     * @return
     *      Noise value, approximately in the range [-1, 1].
     * 
     * @throws illegal_argument_exception (In debug builds)
     *      If octaves is not greater than zero.
     */
    T get3(
        const T& x,
        const T& y,
        const T& z,
        int octaves,
        const T& lacunarity,
        const T& persistence
    ) const;
private:
    /**
     * 
     */
    base_vec1<T> at1(long x) const;
    
    /**
     * 
     */
    base_vec2<T> at2(long x, long y) const;
    
    /**
     * 
     */
    base_vec3<T> at3(long x, long y, long z) const;
};

    template<typename T>
    T perlin_noise<T>::get1(const T& x) const {
        T fx = math::floor(x);
        T lx = x - fx;

        long int_x = static_cast<long>(fx);

        const base_vec1<T> ga = at1(int_x);
        const base_vec1<T> gb = at1(int_x + 1);
        const base_vec1<T> la(lx);
        const base_vec1<T> lb(lx - 1);

        T i = ga.dot(la);
        T j = gb.dot(lb);

        T lx_curved = math::quintic(lx);
        
        T ax = math::lerp(i, j, lx_curved);

        return ax;
    }
    
    template<typename T>
    T perlin_noise<T>::get1(const T& x, int octaves) const {
        return get1(x, octaves, T(2), T(0.5));
    }
    
    template<typename T>
    T perlin_noise<T>::get1(
        const T& x,
        int octaves,
        const T& lacunarity,
        const T& persistence
    ) const {
        JSTD_DEBUG_CODE
        (
            if (octaves <= 0) throw_except<illegal_argument_exception>("'octaves' %i is illegal value", octaves);    
        )
        T accum = 0;
        T freeq = 1;
        T ampl  = 1;
        T r = 0;
        while (octaves--)
        {
            accum += get1(x * freeq) * ampl;
            r       += ampl;
            freeq   *= lacunarity;
            ampl    *= persistence;
        }
        return accum / r;
    }

    template<typename T>
    base_vec1<T> perlin_noise<T>::at1(long x) const {
        unsigned long h = hash1d(x, m_seed);
        h %= 2;
        switch (h)
        {
            case 0: return base_vec1<T>( 1);
            case 1: return base_vec1<T>(-1);
            default:
                return base_vec1<T>(0);
        }
    }

    template<typename T>
    T perlin_noise<T>::get2(const T& x, const T& y) const {
        T fx = math::floor(x);
        T fy = math::floor(y);
        T lx = x - fx;
        T ly = y - fy;

        long int_x = static_cast<long>(fx);
        long int_y = static_cast<long>(fy);

        const base_vec2<T> ga = at2(int_x,       int_y);
        const base_vec2<T> gb = at2(int_x + 1,   int_y);
        const base_vec2<T> gc = at2(int_x,       int_y + 1);
        const base_vec2<T> gd = at2(int_x + 1,   int_y + 1);
        
        const base_vec2<T> la(lx,      ly);
        const base_vec2<T> lb(lx - 1,  ly);
        const base_vec2<T> lc(lx,      ly - 1);
        const base_vec2<T> ld(lx - 1,  ly-1);

        /*
            i---j
            |   |
            k---l
        */

        T i = ga.dot(la);
        T j = gb.dot(lb);
        T k = gc.dot(lc);
        T l = gd.dot(ld);

        T lx_curved = math::quintic(lx);
        T ly_curved = math::quintic(ly);
        
        T ax = math::lerp(i, j, lx_curved);
        T bx = math::lerp(k, l, lx_curved);
        T ay = math::lerp(ax, bx, ly_curved);

        return ay;
    }

    template<typename T>
    T perlin_noise<T>::get2(const T& x, const T& y, int octaves) const {
        return get2(x, y, octaves, T(2), T(0.5));
    }

    template<typename T>
    T perlin_noise<T>::get2(
        const T& x,
        const T& y,
        int octaves,
        const T& lacunarity,
        const T& persistence
    ) const {
        JSTD_DEBUG_CODE
        (
            if (octaves <= 0) throw_except<illegal_argument_exception>("'octaves' %i is illegal value", octaves);    
        )
        T accum = 0;
        T freeq = 1;
        T ampl  = 1;
        T r = 0;
        while (octaves--)
        {
            accum += get2(x * freeq, y * freeq) * ampl;
            r       += ampl;
            freeq   *= lacunarity;
            ampl    *= persistence;
        }
        return accum / r;
    }

    template<typename T>
    base_vec2<T> perlin_noise<T>::at2(long x, long y) const {
        unsigned long h = hash2d(x, y, m_seed);
        h %= 4;
        switch (h)
        {
            case 0: return base_vec2<T>( 1, 0);
            case 1: return base_vec2<T>(-1, 0);
            case 2: return base_vec2<T>(0,  1);
            case 3: return base_vec2<T>(0, -1);
            default:
                return base_vec2<T>(0, 0);
        }
    }
    
    template<typename T>
    T perlin_noise<T>::get3(const T& x, const T& y, const T& z) const {
        typedef base_vec3<T> v3;
        
        T fx = math::floor(x);
        T fy = math::floor(y);
        T fz = math::floor(z);
        T lx = x - fx;
        T ly = y - fy;
        T lz = z - fz;

        long int_x = static_cast<long>(fx);
        long int_y = static_cast<long>(fy);
        long int_z = static_cast<long>(fz);

        T a0 = at3(int_x,       int_y,     int_z).dot(v3(lx,      ly,     lz));
        T b0 = at3(int_x + 1,   int_y,     int_z).dot(v3(lx - 1,  ly,     lz));
        T c0 = at3(int_x,       int_y + 1, int_z).dot(v3(lx,      ly - 1, lz));
        T d0 = at3(int_x + 1,   int_y + 1, int_z).dot(v3(lx - 1,  ly - 1, lz));
        
        T a1 = at3(int_x,       int_y,     int_z + 1).dot(v3(lx,      ly,     lz - 1));
        T b1 = at3(int_x + 1,   int_y,     int_z + 1).dot(v3(lx - 1,  ly,     lz - 1));
        T c1 = at3(int_x,       int_y + 1, int_z + 1).dot(v3(lx,      ly - 1, lz - 1));
        T d1 = at3(int_x + 1,   int_y + 1, int_z + 1).dot(v3(lx - 1,  ly - 1, lz - 1));
        
        T t1;
        {
            T i = math::lerp(a0, b0, lx);
            T j = math::lerp(c0, d0, lx);
            t1  = math::lerp(i,  j,  ly);
        }
        T t2;
        {
            T i = math::lerp(a1, b1, lx);
            T j = math::lerp(c1, d1, lx);
            t2  = math::lerp(i,  j,  ly);
        }

        T r = math::lerp(t1, t2, lz);

        return r;
    }

    template<typename T>
    T perlin_noise<T>::get3(const T& x, const T& y, const T& z, int octaves) const {
        return get3(x, y, z, octaves, T(2), T(0.5));
    }

    template<typename T>
    T perlin_noise<T>::get3(
        const T& x,
        const T& y,
        const T& z,
        int octaves,
        const T& lacunarity,
        const T& persistence
    ) const {
        JSTD_DEBUG_CODE
        (
            if (octaves <= 0) throw_except<illegal_argument_exception>("'octaves' %i is illegal value", octaves);    
        )
        T accum = 0;
        T freeq = 1;
        T ampl  = 1;
        T r = 0;
        while (octaves--)
        {
            accum += get3(x * freeq, y * freeq, z * freeq) * ampl;
            r       += ampl;
            freeq   *= lacunarity;
            ampl    *= persistence;
        }
        return accum / r;
    }

    template<typename T>
    base_vec3<T> perlin_noise<T>::at3(long x, long y, long z) const {
        unsigned long h = hash3d(x, y, z, m_seed);
        h %= 4;

        switch (h)
        {
            case 0:  return base_vec3<T>( 1, 0,  0);
            case 1:  return base_vec3<T>(-1, 0,  0);
            case 2:  return base_vec3<T>(0,  1,  0);
            case 3:  return base_vec3<T>(0, -1,  0);
            case 4:  return base_vec3<T>( 1, 0,  1);
            case 5:  return base_vec3<T>(-1, 0,  1);
            case 6:  return base_vec3<T>(0,  1,  1);
            case 7:  return base_vec3<T>(0, -1,  1);
            case 8:  return base_vec3<T>( 1, 0, -1);
            case 9:  return base_vec3<T>(-1, 0, -1);
            case 10: return base_vec3<T>(0,  1, -1);
            case 11: return base_vec3<T>(0, -1, -1);
            default:
                return base_vec3<T>(0, 0, 0);
        }
    }

} //namespace tc

#endif//JSTD_CPP_LANG_UTILS_SMOOTH_NOISE_H