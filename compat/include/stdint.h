/*
 * stdint.h - the C99 header that VC9 does not have (Visual C++ got it in 2010).
 *
 * Usage:  cl /I<vc9-toolset>\compat\include ...
 *
 * Optional: nothing in this repository adds the folder to an include path.
 * It is for cl.exe.  clang has its own <stdint.h>, which is used when both are
 * on the include path.
 *
 * The limits have the same text as in the SDK's intsafe.h and VC9's wchar.h:
 * cl.exe does not warn about an identical second definition, so the headers
 * can be included in any order.
 */
#ifndef VC9_COMPAT_STDINT_H
#define VC9_COMPAT_STDINT_H

#if defined(_MSC_VER) && _MSC_VER >= 1600 && !defined(__clang__)
#error "This compiler has its own stdint.h: take compat/include off the include path"
#endif

/* clang's header looks for the next <stdint.h> too, so this one has to define
   everything when it is the last of them, and nothing when it is not. */
#if defined(__clang__)
#if __has_include_next(<stdint.h>)
#include_next <stdint.h>
#define VC9_COMPAT_STDINT_FROM_CLANG
#endif
#endif

#ifndef VC9_COMPAT_STDINT_FROM_CLANG

#include <crtdefs.h> /* intptr_t, uintptr_t */
#include <limits.h>  /* SIZE_MAX */

typedef signed char        int8_t;
typedef short              int16_t;
typedef int                int32_t;
typedef __int64            int64_t;
typedef unsigned char      uint8_t;
typedef unsigned short     uint16_t;
typedef unsigned int       uint32_t;
typedef unsigned __int64   uint64_t;

typedef signed char        int_least8_t;
typedef short              int_least16_t;
typedef int                int_least32_t;
typedef __int64            int_least64_t;
typedef unsigned char      uint_least8_t;
typedef unsigned short     uint_least16_t;
typedef unsigned int       uint_least32_t;
typedef unsigned __int64   uint_least64_t;

/* The same sizes as in Visual C++ 2010 and later. */
typedef signed char        int_fast8_t;
typedef int                int_fast16_t;
typedef int                int_fast32_t;
typedef __int64            int_fast64_t;
typedef unsigned char      uint_fast8_t;
typedef unsigned int       uint_fast16_t;
typedef unsigned int       uint_fast32_t;
typedef unsigned __int64   uint_fast64_t;

typedef __int64            intmax_t;
typedef unsigned __int64   uintmax_t;

/* Defined for C++ without __STDC_LIMIT_MACROS too, as in Visual C++ 2010. */
#define INT8_MIN         (-127i8 - 1)
#define INT16_MIN        (-32767i16 - 1)
#define INT32_MIN        (-2147483647i32 - 1)
#define INT64_MIN        (-9223372036854775807i64 - 1)
#define INT8_MAX         127i8
#define INT16_MAX        32767i16
#define INT32_MAX        2147483647i32
#define INT64_MAX        9223372036854775807i64
#define UINT8_MAX        0xffui8
#define UINT16_MAX       0xffffui16
#define UINT32_MAX       0xffffffffui32
#define UINT64_MAX       0xffffffffffffffffui64

#define INT_LEAST8_MIN   INT8_MIN
#define INT_LEAST16_MIN  INT16_MIN
#define INT_LEAST32_MIN  INT32_MIN
#define INT_LEAST64_MIN  INT64_MIN
#define INT_LEAST8_MAX   INT8_MAX
#define INT_LEAST16_MAX  INT16_MAX
#define INT_LEAST32_MAX  INT32_MAX
#define INT_LEAST64_MAX  INT64_MAX
#define UINT_LEAST8_MAX  UINT8_MAX
#define UINT_LEAST16_MAX UINT16_MAX
#define UINT_LEAST32_MAX UINT32_MAX
#define UINT_LEAST64_MAX UINT64_MAX

#define INT_FAST8_MIN    INT8_MIN
#define INT_FAST16_MIN   INT32_MIN
#define INT_FAST32_MIN   INT32_MIN
#define INT_FAST64_MIN   INT64_MIN
#define INT_FAST8_MAX    INT8_MAX
#define INT_FAST16_MAX   INT32_MAX
#define INT_FAST32_MAX   INT32_MAX
#define INT_FAST64_MAX   INT64_MAX
#define UINT_FAST8_MAX   UINT8_MAX
#define UINT_FAST16_MAX  UINT32_MAX
#define UINT_FAST32_MAX  UINT32_MAX
#define UINT_FAST64_MAX  UINT64_MAX

#ifdef _WIN64
#define INTPTR_MIN       INT64_MIN
#define INTPTR_MAX       INT64_MAX
#define UINTPTR_MAX      UINT64_MAX
#else
#define INTPTR_MIN       INT32_MIN
#define INTPTR_MAX       INT32_MAX
#define UINTPTR_MAX      UINT32_MAX
#endif

#define INTMAX_MIN       INT64_MIN
#define INTMAX_MAX       INT64_MAX
#define UINTMAX_MAX      UINT64_MAX

#define PTRDIFF_MIN      INTPTR_MIN
#define PTRDIFF_MAX      INTPTR_MAX
#define SIG_ATOMIC_MIN   INT32_MIN
#define SIG_ATOMIC_MAX   INT32_MAX
#define WCHAR_MIN        0
#define WCHAR_MAX        0xffff
#define WINT_MIN         0
#define WINT_MAX         0xffff

/* C99 wants the promoted type, so the small ones have no i8, i16, ui8 or ui16. */
#define INT8_C(x)        (x)
#define INT16_C(x)       (x)
#define INT32_C(x)       (x)
#define INT64_C(x)       x##i64
#define UINT8_C(x)       (x)
#define UINT16_C(x)      (x)
#define UINT32_C(x)      x##u
#define UINT64_C(x)      x##ui64
#define INTMAX_C(x)      INT64_C(x)
#define UINTMAX_C(x)     UINT64_C(x)

#endif /* VC9_COMPAT_STDINT_FROM_CLANG */
#endif /* VC9_COMPAT_STDINT_H */
