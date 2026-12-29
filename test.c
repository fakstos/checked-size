#include "checked_size.h"

#include <stdio.h>

static int failures = 0;

#define CHECK(x) \
    do { \
        if (!(x)) { \
            printf("%s:%d: failed: %s\n", __FILE__, __LINE__, #x); \
            failures++; \
        } \
    } while (0)

#define MAX CHECKED_SIZE_MAX
#define UNSET ((size_t)12345)

/* Values around the limits, checked against properties of exact math. */
static void test_limits(void) {
    static const size_t v[] = {0, 1, 2, 3, 7, 8, 255, 256, 65535, 65536,
                               MAX / 3, MAX / 2 - 1, MAX / 2, MAX / 2 + 1,
                               MAX - 8, MAX - 1, MAX};
    const size_t n = sizeof v / sizeof v[0];
    size_t i, j, out;
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            const size_t a = v[i], b = v[j];
            out = UNSET;
            if (size_add(a, b, &out)) CHECK(out >= a && out - a == b);
            else CHECK(out == UNSET && (size_t)(a + b) < a);
            out = UNSET;
            if (size_sub(a, b, &out)) CHECK(b <= a && out + b == a);
            else CHECK(out == UNSET && b > a);
            out = UNSET;
            if (size_mul(a, b, &out)) CHECK(b == 0 ? out == 0 : (out / b == a && out % b == 0));
            else CHECK(out == UNSET && (size_t)(a * b) / b != a);
        }
    }
}

int main(void) {
    size_t out = UNSET;
    int i = -1;
    long l = -1;

    test_limits();

    CHECK(size_array(16, 10, 4, &out) && out == 56);
    CHECK(size_array(0, 0, 4, &out) && out == 0);
    out = UNSET;
    CHECK(!size_array(0, MAX / 4 + 1, 4, &out) && out == UNSET);
    CHECK(!size_array(16, MAX / 4, 4, &out) && out == UNSET);

    CHECK(size_align(0, 8, &out) && out == 0);
    CHECK(size_align(1, 8, &out) && out == 8);
    CHECK(size_align(8, 8, &out) && out == 8);
    CHECK(size_align(10, 3, &out) && out == 12);
    CHECK(size_align(MAX - 7, 8, &out) && out == MAX - 7);
    out = UNSET;
    CHECK(!size_align(MAX - 6, 8, &out) && out == UNSET);
    CHECK(!size_align(5, 0, &out) && out == UNSET);

    CHECK(size_in_range(0, 0, 0));
    CHECK(size_in_range(2, 3, 5));
    CHECK(size_in_range(5, 0, 5));
    CHECK(!size_in_range(2, 4, 5));
    CHECK(!size_in_range(6, 0, 5));
    CHECK(!size_in_range(2, MAX, 5)); /* 2 + MAX wraps to 1 */

    CHECK(size_to_int((size_t)INT_MAX, &i) && i == INT_MAX);
    i = -1;
    CHECK(!size_to_int((size_t)INT_MAX + 1, &i) && i == -1);
    CHECK(size_to_long(7, &l) && l == 7);
    l = -1;
    CHECK(!size_to_long(MAX, &l) && l == -1);

    if (failures) {
        printf("%d checks failed\n", failures);
        return 1;
    }
    printf("all checks passed\n");
    return 0;
}
