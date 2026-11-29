*This project has been created as part of the 42 curriculum by ykhaldou.*

# ft_printf

## Description
The goal of this project is to recode the standard C library function `printf(3)`.

`ft_printf` parses a format string and prints its arguments to the standard output (file descriptor 1) using only the `write` system call. It handles the mandatory conversion specifiers: `%c`, `%s`, `%p`, `%d`, `%i`, `%u`, `%x`, `%X`, and `%%`. The function returns the total number of bytes written to the output, or `-1` if an error occurs (such as a failed write operation).

Conversions:

```
%:                  (% character)
c:   char           (character)
s:   char *         (string)
p:   void *         (pointer's address)
u:   unsigned int   (unsigned decimal integer)
x/X: unsigned int   (hexadecimal)
d/i: int            (integer)
```

## Instructions

### Compilation
To compile the project and create the static library, run:
```bash
make
```
This will generate the `libftprintf.a` file at the root of the repository.

### Usage
To use `ft_printf`, include the header and compile your source files alongside the static library:

```c
#include "ft_printf.h"

int main(void)
{
    int ret = ft_printf("Hello, %s!\n", "There");
}
```

Compile with project:
```bash
cc main.c libftprintf.a -o program
```

## Algorithm and Justification

### Algorithm: Format Parsing and Dispatch
The core algorithm is a linear parser that iterates through the format string character by character:
1. **Literal Characters:** If the current character is not `%`, it is printed directly via `ft_putchar`, and the character count is incremented.
2. **Conversion Specifications:** If the character is `%`, the parser advances the string pointer and passes the next character to `ft_conversion()` alongside the `va_list`.
3. **Dispatch Logic:** `ft_conversion()` matches the specifier character and calls the appropriate helper function. Crucially, it dictates the exact type extracted by `va_arg`.
4. **Error Propagation:** Every helper function returns the number of bytes written or `-1`. The main `ft_printf` loop checks this return value at every iteration. If `-1` is encountered, parsing halts immediately to prevent further output, `va_end` is called, and `-1` is returned.

## Resources

### General resources
- https://www.geeksforgeeks.org/c/variadic-functions-in-c/
- https://42-cursus.gitbook.io/guide/1-rank-01/ft_printf
- https://www.ibm.com/docs/en/i/7.4.0?topic=functions-printf-print-formatted-characters
- https://mefmobile.org/what-is-va_list-in-c-how-it-powers-ft_printf/

### AI Usage
AI was used as an educational and debugging tool during this project. Specifically, it was used for the following tasks:
*   **Theory & ABI Understanding:** Breaking down the handling of variadic arguments, including the register save area, `gp_offset`, `fp_offset`, and why default argument promotions dictate the types passed to `va_arg`, etc.
*   **Code Review:** Reviewing the final implementation of the parsing loop to catch precedence bugs and ensuring the recursive functions correctly propagate `-1`.
*   **Documentation:** Structuring and phrasing the technical justifications in this README.


