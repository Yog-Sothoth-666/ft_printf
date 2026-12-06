*This project has been created as part of the 42 curriculum by ykhaldou.*

# ft_printf

## Description

`ft_printf` is a re-implementation of the C standard library function `printf(3)`, built as a static library (`libftprintf.a`). It parses a format string and writes the formatted output to the standard output using only the `write` system call. The project's goal is to learn how variadic functions work (`va_list`, `va_start`, `va_arg`, `va_end`) and how to structure a small, modular formatting engine.

Prototype:

```c
int ft_printf(const char *format, ...);
```

The function returns the total number of bytes written, or `-1` if an error occurs (for example, a failed `write`, a `NULL` format string, or a format string ending with a lone `%`).

### Supported conversions

| Specifier | Argument type  | Output                                  |
|-----------|----------------|-----------------------------------------|
| `%c`      | `int`          | A single character                      |
| `%s`      | `char *`       | A string (`(null)` if the pointer is `NULL`) |
| `%p`      | `void *`       | A pointer in hexadecimal, prefixed with `0x` (`(nil)` for `NULL`) |
| `%d`      | `int`          | A signed decimal integer                |
| `%i`      | `int`          | A signed decimal integer                |
| `%u`      | `unsigned int` | An unsigned decimal integer             |
| `%x`      | `unsigned int` | Hexadecimal, lowercase                  |
| `%X`      | `unsigned int` | Hexadecimal, uppercase                  |
| `%%`      | none           | A literal `%`                           |

Only the mandatory part is implemented: flags, field width and precision are not supported.

## Instructions

### Compilation

The library is compiled with `cc -Wall -Wextra -Werror`.

| Command       | Effect                                      |
|---------------|---------------------------------------------|
| `make`        | Builds `libftprintf.a` at the repository root |
| `make clean`  | Removes the object files                    |
| `make fclean` | Removes the object files and the library    |
| `make re`     | Rebuilds the library from scratch           |

### Usage

Include the header in your source file and link against the library:

```c
#include "ft_printf.h"

int	main(void)
{
	int	len;

	len = ft_printf("Execute, %s %d!\n", "Order", 66);
	ft_printf("Printed %d bytes.\n", len);
	return (0);
}
```

```bash
make
cc -Wall -Wextra -Werror main.c libftprintf.a -o program
./program
```

### Project structure

| File                  | Content                                              |
|-----------------------|------------------------------------------------------|
| `ft_printf.h`         | Prototypes and required includes                     |
| `ft_printf.c`         | `ft_printf` (format parsing) and `ft_conversion`     |
| `ft_printf_utils.c`   | `ft_putchar`, `ft_putstr`, `ft_putnbr`, `ft_putunbr` |
| `ft_printf_utils_2.c` | `ft_puthex_lower`, `ft_puthex_upper`, `ft_putptr`    |

## Algorithm and justification

### Format parsing and dispatch

`ft_printf` is a single linear pass over the format string:

1. **Literal characters.** Any character other than `%` is written directly with `ft_putchar`.
2. **Conversions.** On `%`, the parser advances one character and passes it to `ft_conversion` together with the `va_list`.
3. **Dispatch.** `ft_conversion` selects the helper matching the specifier. This is also where the type read by `va_arg` is chosen, which must match the type actually passed by the caller: `char` is promoted to `int`, so `%c` reads an `int`, and pointers are read as `void *`.
4. **Error propagation.** Every helper returns the number of bytes written or `-1`. `ft_printf` checks this value after each step, and on `-1` it stops immediately, calls `va_end` and returns `-1`.

### Design choices

- **Dispatch by `if / else if` chain.** With nine specifiers, a chain is the simplest and most readable option and fits the 42 Norm. A lookup table of function pointers would add complexity without a real benefit at this size.
- **Recursive number conversion.** Digits are produced most-significant first by recursing on `n / base` before printing `n % base`. This avoids a temporary buffer and any dynamic allocation, so there is nothing to free and no allocation failure path. Recursion depth is bounded by the number of digits (at most 20 for a 64-bit value).
- **Shared hexadecimal helpers.** `%p` reuses `ft_puthex_lower` after printing the `0x` prefix, so pointer formatting is not duplicated.
- **Unbuffered output.** Each character is written with its own `write` call. This keeps the code minimal and makes error handling exact (the count returned is always what was actually written), at the cost of speed compared to a buffered implementation.
- **Unknown specifiers.** For an unsupported specifier, `%` followed by the character is printed as-is and counted. The behavior is undefined in the C standard, so this is a deliberate, documented choice.

## Resources

### References

- `man 3 printf`, `man 3 stdarg`
- [Variadic functions in C (GeeksforGeeks)](https://www.geeksforgeeks.org/c/variadic-functions-in-c/)
- [ft_printf guide (42 Cursus gitbook)](https://42-cursus.gitbook.io/guide/1-rank-01/ft_printf)
- [printf() reference (IBM Docs)](https://www.ibm.com/docs/en/i/7.4.0?topic=functions-printf-print-formatted-characters)
- [What is `va_list` in C and how it powers ft_printf](https://mefmobile.org/what-is-va_list-in-c-how-it-powers-ft_printf/)

### Use of AI

AI was used as a learning and review tool, not to produce the implementation. Specifically:

- **Theory:** understanding how variadic arguments are passed (register save area, `gp_offset`, `fp_offset`) and why default argument promotions determine the types given to `va_arg`.
- **Code review:** checking the parsing loop for precedence bugs and verifying that the recursive helpers correctly propagate `-1`.
- **Documentation:** structuring and phrasing this README.
