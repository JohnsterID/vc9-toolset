/* compat/include/stdint.h: types, limits and constants, as C and as C++ (/TP).
   HEADERS_FIRST: the headers that define some of the same limits come first. */
#ifdef HEADERS_FIRST
#include <wchar.h>
#include <windows.h>
#include <intsafe.h>
#endif
#include <stdint.h>
#include <limits.h>
#include <stddef.h>
#include <stdio.h>
#include <wchar.h>
#include <windows.h>
#include <intsafe.h>

/* The preprocessor has to be able to use them */
#if INT8_MIN != -128 || INT8_MAX != 127 || UINT8_MAX != 255
#error "8 bit limits"
#endif
#if INT16_MIN != -32768 || INT16_MAX != 32767 || UINT16_MAX != 65535
#error "16 bit limits"
#endif
#if INT32_MAX != 0x7fffffff || UINT32_MAX != 0xffffffffu
#error "32 bit limits"
#endif
#if INT64_MAX <= UINT32_MAX || UINT64_MAX <= INT64_MAX
#error "64 bit limits"
#endif
#if INTPTR_MAX < INT32_MAX || UINTPTR_MAX != SIZE_MAX
#error "pointer limits"
#endif

static int failures = 0;

#define CHECK(condition) \
    do { if (!(condition)) { printf("FAIL line %d: %s\n", __LINE__, #condition); ++failures; } } while (0)

/* Size, sign and limits of a type: the smallest and the largest value are one step apart */
#define CHECK_SIGNED(type, bits, low, high) \
    do { type value = (type)(low); CHECK(sizeof(type) * 8 == (bits)); CHECK(value < 0); CHECK(value == (low)); \
         CHECK((type)(high) == (high)); CHECK((type)~value == (high)); } while (0)
#define CHECK_UNSIGNED(type, bits, high) \
    do { type value = (type)(high); CHECK(sizeof(type) * 8 == (bits)); CHECK(value > 0); CHECK(value == (high)); \
         CHECK((type)~value == 0); } while (0)

int main(void) {
    const int pointer_bits = (int)sizeof(void *) * 8;

    CHECK_SIGNED(int8_t, 8, INT8_MIN, INT8_MAX);
    CHECK_SIGNED(int16_t, 16, INT16_MIN, INT16_MAX);
    CHECK_SIGNED(int32_t, 32, INT32_MIN, INT32_MAX);
    CHECK_SIGNED(int64_t, 64, INT64_MIN, INT64_MAX);
    CHECK_UNSIGNED(uint8_t, 8, UINT8_MAX);
    CHECK_UNSIGNED(uint16_t, 16, UINT16_MAX);
    CHECK_UNSIGNED(uint32_t, 32, UINT32_MAX);
    CHECK_UNSIGNED(uint64_t, 64, UINT64_MAX);

    CHECK_SIGNED(int_least8_t, 8, INT_LEAST8_MIN, INT_LEAST8_MAX);
    CHECK_SIGNED(int_least16_t, 16, INT_LEAST16_MIN, INT_LEAST16_MAX);
    CHECK_SIGNED(int_least32_t, 32, INT_LEAST32_MIN, INT_LEAST32_MAX);
    CHECK_SIGNED(int_least64_t, 64, INT_LEAST64_MIN, INT_LEAST64_MAX);
    CHECK_UNSIGNED(uint_least8_t, 8, UINT_LEAST8_MAX);
    CHECK_UNSIGNED(uint_least16_t, 16, UINT_LEAST16_MAX);
    CHECK_UNSIGNED(uint_least32_t, 32, UINT_LEAST32_MAX);
    CHECK_UNSIGNED(uint_least64_t, 64, UINT_LEAST64_MAX);

    CHECK_SIGNED(int_fast8_t, 8, INT_FAST8_MIN, INT_FAST8_MAX);
    CHECK_SIGNED(int_fast16_t, sizeof(int_fast16_t) * 8, INT_FAST16_MIN, INT_FAST16_MAX);
    CHECK_SIGNED(int_fast32_t, 32, INT_FAST32_MIN, INT_FAST32_MAX);
    CHECK_SIGNED(int_fast64_t, 64, INT_FAST64_MIN, INT_FAST64_MAX);
    CHECK_UNSIGNED(uint_fast8_t, 8, UINT_FAST8_MAX);
    CHECK_UNSIGNED(uint_fast16_t, sizeof(uint_fast16_t) * 8, UINT_FAST16_MAX);
    CHECK_UNSIGNED(uint_fast32_t, 32, UINT_FAST32_MAX);
    CHECK_UNSIGNED(uint_fast64_t, 64, UINT_FAST64_MAX);

    CHECK_SIGNED(intmax_t, 64, INTMAX_MIN, INTMAX_MAX);
    CHECK_UNSIGNED(uintmax_t, 64, UINTMAX_MAX);
    CHECK_SIGNED(intptr_t, pointer_bits, INTPTR_MIN, INTPTR_MAX);
    CHECK_UNSIGNED(uintptr_t, pointer_bits, UINTPTR_MAX);
    CHECK_SIGNED(ptrdiff_t, pointer_bits, PTRDIFF_MIN, PTRDIFF_MAX);
    CHECK_UNSIGNED(size_t, pointer_bits, SIZE_MAX);
    CHECK_UNSIGNED(wchar_t, 16, WCHAR_MAX);
    CHECK_UNSIGNED(wint_t, 16, WINT_MAX);

    CHECK(sizeof(INT8_C(1)) == sizeof(int) && sizeof(INT16_C(1)) == sizeof(int) && sizeof(INT32_C(1)) == 4);
    CHECK(sizeof(UINT8_C(1)) == sizeof(int) && sizeof(UINT16_C(1)) == sizeof(int) && UINT32_C(0) - 1 > 0);
    CHECK(sizeof(INT64_C(1)) == 8 && sizeof(INTMAX_C(1)) == 8 && INT64_C(0) - 1 < 0);
    CHECK(sizeof(UINT64_C(1)) == 8 && sizeof(UINTMAX_C(1)) == 8 && UINT64_C(0) - 1 > 0);

    printf("stdint.h: _MSC_VER=%d, %d bit, %d failures\n", _MSC_VER, pointer_bits, failures);
    return failures != 0;
}
