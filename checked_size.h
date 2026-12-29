/* checked_size.h - size arithmetic that reports overflow instead of wrapping.
 *
 * Every function returns 1 on success and 0 on failure. On failure the
 * output is not changed. Works as C89 and later, and as C++.
 *
 * SPDX-License-Identifier: MIT
 */
#ifndef CHECKED_SIZE_H
#define CHECKED_SIZE_H

#include <limits.h>
#include <stddef.h>

#if defined(__cplusplus) || (defined(__STDC_VERSION__) && __STDC_VERSION__ >= 199901L)
#define CHECKED_SIZE_FN static inline
#elif defined(__GNUC__)
#define CHECKED_SIZE_FN static __inline__ __attribute__((unused))
#elif defined(_MSC_VER)
#define CHECKED_SIZE_FN static __inline
#else
#define CHECKED_SIZE_FN static
#endif

#ifndef CHECKED_SIZE_MAX
#define CHECKED_SIZE_MAX (~(size_t)0)
#endif

/* *out = a + b */
CHECKED_SIZE_FN int size_add(size_t a, size_t b, size_t *out) {
    if (a > CHECKED_SIZE_MAX - b) return 0;
    *out = a + b;
    return 1;
}

/* *out = a - b, fails if b > a */
CHECKED_SIZE_FN int size_sub(size_t a, size_t b, size_t *out) {
    if (b > a) return 0;
    *out = a - b;
    return 1;
}

/* *out = a * b */
CHECKED_SIZE_FN int size_mul(size_t a, size_t b, size_t *out) {
    if (b != 0 && a > CHECKED_SIZE_MAX / b) return 0;
    *out = a * b;
    return 1;
}

/* *out = header + count * item, the usual size of an allocation */
CHECKED_SIZE_FN int size_array(size_t header, size_t count, size_t item, size_t *out) {
    size_t bytes;
    if (!size_mul(count, item, &bytes)) return 0;
    return size_add(header, bytes, out);
}

/* *out = a rounded up to a multiple of align, which must not be 0 */
CHECKED_SIZE_FN int size_align(size_t a, size_t align, size_t *out) {
    size_t rest;
    if (align == 0) return 0;
    rest = a % align;
    if (rest == 0) {
        *out = a;
        return 1;
    }
    return size_add(a, align - rest, out);
}

/* Does [offset, offset + length) lie inside a buffer of `size` bytes? */
CHECKED_SIZE_FN int size_in_range(size_t offset, size_t length, size_t size) {
    return offset <= size && length <= size - offset;
}

/* *out = (int)a, fails if a does not fit */
CHECKED_SIZE_FN int size_to_int(size_t a, int *out) {
    if (a > (size_t)INT_MAX) return 0;
    *out = (int)a;
    return 1;
}

/* *out = (long)a, fails if a does not fit. long has 32 bits on Windows. */
CHECKED_SIZE_FN int size_to_long(size_t a, long *out) {
    if (a > (size_t)LONG_MAX) return 0;
    *out = (long)a;
    return 1;
}

#endif /* CHECKED_SIZE_H */
