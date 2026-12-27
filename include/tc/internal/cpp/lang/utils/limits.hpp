#ifndef JSTD_CPP_LANG_UTIL_LIMITS_H
#define JSTD_CPP_LANG_UTIL_LIMITS_H

#include <climits>
#include <cfloat>

namespace tc
{

template<typename T>
struct num_limits {};

template<>
struct num_limits<float> {
    constexpr static float lowest() {return -FLT_MAX;}
    constexpr static float min() {return FLT_MIN;}
    constexpr static float max() {return FLT_MAX;}
    constexpr static float epsilon() {return FLT_EPSILON;}
    constexpr static int min_exponent() {return FLT_MIN_EXP;}
    constexpr static int max_exponent() {return FLT_MAX_EXP;}
    constexpr static int min_exponent10() {return FLT_MIN_10_EXP;}
    constexpr static int max_exponent10() {return FLT_MAX_10_EXP;}
};

template<>
struct num_limits<double> {
    constexpr static double lowest() {return -DBL_MAX;}
    constexpr static double min() {return DBL_MIN;}
    constexpr static double max() {return DBL_MAX;}
    constexpr static double epsilon() {return DBL_EPSILON;}
    constexpr static int min_exponent() {return DBL_MIN_EXP;}
    constexpr static int max_exponent() {return DBL_MAX_EXP;}
    constexpr static int min_exponent10() {return DBL_MIN_10_EXP;}
    constexpr static int max_exponent10() {return DBL_MAX_10_EXP;}
};

template<>
struct num_limits<long double> {
    constexpr static long double lowest() {return -LDBL_MAX;}
    constexpr static long double min() {return LDBL_MIN;}
    constexpr static long double max() {return LDBL_MAX;}
    constexpr static long double epsilon() {return LDBL_EPSILON;}
    constexpr static long int min_exponent() {return LDBL_MIN_EXP;}
    constexpr static long int max_exponent() {return LDBL_MAX_EXP;}
    constexpr static long int min_exponent10() {return LDBL_MIN_10_EXP;}
    constexpr static long int max_exponent10() {return LDBL_MAX_10_EXP;}
};

#define TCLIB_NUM_LIMITS(type, min__, max__)\
    template<>\
    struct num_limits<type> {\
        constexpr static type lowest() {return min__;}\
        constexpr static type min() {return min__;}\
        constexpr static type max() {return max__;}\
    };


TCLIB_NUM_LIMITS(char, CHAR_MIN, CHAR_MAX)
TCLIB_NUM_LIMITS(signed char, SCHAR_MIN, SCHAR_MAX)
TCLIB_NUM_LIMITS(unsigned char, 0, UCHAR_MAX)

TCLIB_NUM_LIMITS(wchar_t, WCHAR_MIN, WCHAR_MAX)

TCLIB_NUM_LIMITS(short, SHRT_MIN, SHRT_MAX)
TCLIB_NUM_LIMITS(int, INT_MIN, INT_MAX)
TCLIB_NUM_LIMITS(long, LONG_MIN, LONG_MAX)
TCLIB_NUM_LIMITS(long long, LLONG_MIN, LLONG_MAX)

TCLIB_NUM_LIMITS(unsigned short, 0, USHRT_MAX)
TCLIB_NUM_LIMITS(unsigned int, 0, UINT_MAX)
TCLIB_NUM_LIMITS(unsigned long, 0, ULONG_MAX)
TCLIB_NUM_LIMITS(unsigned long long, 0, ULLONG_MAX)
TCLIB_NUM_LIMITS(bool, false, true)

template<typename T>
struct num_limits<const T> : num_limits<T> {};

template<typename T>
struct num_limits<volatile T> : num_limits<T> {};

#undef TCLIB_NUM_LIMITS

}
#endif