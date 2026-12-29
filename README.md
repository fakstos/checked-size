# checked-size

A tiny C header for size calculations that report overflow instead of silently wrapping around.

Many bugs in file parsers start like this:

```c
char *items = malloc(count * item_size);     /* wraps around: buffer too small */
if (offset + length <= size) { ... }         /* wraps around: check passes */
fseek(file, (int)chunk_size, SEEK_CUR);      /* becomes negative: seeks backwards */
```

With `checked_size.h`:

```c
#include "checked_size.h"

size_t bytes;
if (!size_mul(count, item_size, &bytes)) return ERROR_TOO_LARGE;
char *items = malloc(bytes);

if (size_in_range(offset, length, size)) { ... }

long step;
if (!size_to_long(chunk_size, &step)) return ERROR_TOO_LARGE;
fseek(file, step, SEEK_CUR);
```

## Functions

| Function | Result |
|---|---|
| `size_add(a, b, &out)` | `a + b` |
| `size_sub(a, b, &out)` | `a - b`, fails if `b > a` |
| `size_mul(a, b, &out)` | `a * b` |
| `size_array(header, count, item, &out)` | `header + count * item` |
| `size_align(a, align, &out)` | `a` rounded up to a multiple of `align` |
| `size_in_range(offset, length, size)` | is the range inside a buffer of `size` bytes? |
| `size_to_int(a, &out)` | `a` as an `int` |
| `size_to_long(a, &out)` | `a` as a `long` |

They return 1 on success and 0 on failure. On failure, `out` is not changed.

## Use

Copy `checked_size.h` into your project. It works with C89 and later and with C++, and has no dependencies.

All values are `size_t`. A 64-bit or negative value must be checked **before** it is converted to `size_t`, otherwise it may already be wrong when it gets here.

If you can use C23, look at the standard `<stdckdint.h>` first. It covers add, subtract and multiply.

## Tests

```
cc -Wall -Wextra test.c -o test && ./test
```

## License

MIT. Written with the help of Claude, an AI tool.
