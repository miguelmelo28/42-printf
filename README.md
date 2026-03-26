*This project has been created as part of the 42 curriculum by mmelo.*
# ft_printf

## Description

`ft_printf` is a partial reimplementation of the C standard library function `printf`. The goal of the project is to understand variadic functions, string parsing, and low-level output formatting by building the function from scratch without using the original `printf`.

The implementation handles the following conversion specifiers:

- `%c` — character
- `%s` — string
- `%p` — pointer address (hexadecimal)
- `%d` / `%i` — signed decimal integer
- `%u` — unsigned decimal integer
- `%x` — unsigned hexadecimal (lowercase)
- `%X` — unsigned hexadecimal (uppercase)
- `%%` — literal percent sign

The function returns the total number of characters written, or `-1` on error, matching the behavior of the real `printf`. 

---

## Instructions

### Compilation
 
Run make at the root:
 
```bash
make
```
 
This produces `libftprintf.a`, a static library archive.
 
Available make targets:
- `make` — builds the library
- `make clean` — removes object files
- `make fclean` — removes object files and the library
- `make re` — full rebuild


### Usage
 
Compile your program like this:
```bash
gcc main.c -L. -lftprintf -o my_program
```

Use it exactly like `printf`:

```c
#include "ft_printf.h"

int main(void)
{
    ft_printf("Hello, %s!\n", "world");
    ft_printf("Decimal: %d | Hex: %x | Pointer: %p\n", 42, 255, &main);
    return (0);
}
```

---

## Algorithm

### Parsing Strategy

The core of the implementation is a two-function loop in `ft_printf`:

1. `print()` scans the format string character by character, writing literal characters directly to stdout via `write`. When it encounters a `%` followed by a valid specifier, it stops and returns a pointer to the specifier character.
2. Back in `ft_printf`, the specifier is identified and the correct `va_arg` call is made to retrieve the next variadic argument. The argument is dispatched to either `int_print` (for `c`, `d`, `i`, `u`, `x`, `X`) or `ptr_print` (for `s`, `p`).
3. `print()` is then called again starting from the character after the specifier, continuing the scan.

This approach avoids building any intermediate buffers — output is written incrementally as the format string is consumed. The loop terminates when `print()` returns `NULL`, meaning the end of the format string has been reached with no more specifiers.

### Why This Design

The decision to split parsing from argument handling keeps responsibilities clearly separated. `print()` only deals with literal output and specifier detection — it never touches `va_list`. `ft_printf` owns the `va_list` and all type decisions. This makes the code easier to reason about and easier to extend (for example, adding flag parsing would only require modifying the specifier detection in `print()` and the dispatch logic in `ft_printf`).

The distinction between `int_print` and `ptr_print` is necessary because all integer types narrower than `int` are promoted to `int` by default argument promotions when passed through `...`, while pointers must be read as `void *`.

### Character counting

A single `count` integer is passed by pointer through every output helper. Each `write` call increments it by the number of bytes written. This gives an accurate total that is returned at the end, matching the return of the real `printf`.

---

## Resources

### Documentation and References

- [C Standard — ISO/IEC 9899](https://www.iso.org/standard/74528.html) — the authoritative reference for `printf` behavior, variadic functions, and default argument promotions
- [cppreference — printf](https://en.cppreference.com/w/c/io/fprintf) — practical reference for format specifiers and return values
- [cppreference — va_arg / stdarg.h](https://en.cppreference.com/w/c/variadic) — reference for `va_start`, `va_arg`, `va_copy`, and `va_end`
- [Linux man page — printf(3)](https://man7.org/linux/man-pages/man3/printf.3.html) — behavior of the real `printf` including edge cases and error returns

### AI Usage

Claude (claude.ai) was used during this project as a learning and explanation tool. Specifically:

- To understand how variadic functions work internally (`va_list`, `va_start`, `va_arg`, `va_end`)
- To clarify the difference between macros and functions and why `stdarg.h` uses macros
- To understand default argument promotions and why types like `float` and `char` cannot be read directly with `va_arg`
- To understand the difference between `%d`, `%i`, `%u`, `%x`, and `%X` and what types they expect
- To understand what `printf` returns and when `-1` is appropriate

AI was not used to generate implementation code directly.