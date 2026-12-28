*This project has been created as part of the 42 curriculum by ayouel-h.*

# ft_printf

## Description

The goal of this project is to recode `printf()` from the libc, and to learn how variadic functions work in C with `va_start`, `va_arg` and `va_end`.

`ft_printf(format, ...)` writes `format` to the standard output, replacing each conversion with the matching argument, and returns the number of characters printed, or `-1` if an error occurs. It is built as the static library `libftprintf.a`.

Supported conversions:

| Conversion | Prints |
|---|---|
| `%c` | a single character |
| `%s` | a string (`(null)` for a `NULL` pointer) |
| `%p` | a pointer in hexadecimal with the `0x` prefix (`(nil)` for `NULL`) |
| `%d` `%i` | a signed decimal integer |
| `%u` | an unsigned decimal integer |
| `%x` `%X` | an unsigned integer in lowercase or uppercase hexadecimal |
| `%%` | a percent sign |

The bonus adds the flags `-`, `0`, `.`, `#`, `+`, ` ` (space) and the minimum field width, in any combination.

## Instructions

Build the library:

```sh
make          # mandatory part
make bonus    # bonus part (flags and field width)
make clean    # remove object files
make fclean   # remove object files and libftprintf.a
make re       # rebuild from scratch
```

Run this script from the repository root. It creates a `main.c` that prints the same format with `printf` and `ft_printf`, then compiles and runs it:

```sh
make bonus

cat > main.c << 'EOF'
#include <stdio.h>
#include "ft_printf_bonus.h"

int	main(void)
{
	int	a;
	int	b;

	a = printf("[%c|%s|%p|%d|%u|%x|%X|%%]\n", 'a', "str", &a, -42, 42, 255, 255);
	b = ft_printf("[%c|%s|%p|%d|%u|%x|%X|%%]\n", 'a', "str", &a, -42, 42, 255, 255);
	printf("printf: %d, ft_printf: %d\n", a, b);
	a = printf("[%-6d|%06d|%.3d|%#x|%+d|% d|%10.2s]\n", 4, -4, 4, 255, 4, 4, "abc");
	b = ft_printf("[%-6d|%06d|%.3d|%#x|%+d|% d|%10.2s]\n", 4, -4, 4, 255, 4, 4, "abc");
	printf("printf: %d, ft_printf: %d\n", a, b);
	return (0);
}
EOF

cc -Wall -Wextra -Werror main.c -L. -lftprintf -o test
./test
```

For the mandatory part, run `make` and include `ft_printf.h` instead.

## Algorithm

### Explanation

`ft_printf` walks through the format string. Every character that is not `%` is written as it is. When it finds a `%`, it handles one conversion in three steps: parse, compute, print.

**1. Parse** (`ft_parse.c`): the characters after `%` are read into a `t_unit`, which describes what was asked:

```
left_align | zero_pad | alt_form | show_sign | space | width | precision | conversion
```

The flags come first, then the width, then `.` and the precision, then the conversion letter. Numbers are read with `ft_atoi`, which returns `NUM_ERROR` if the value does not fit in an `int`.

**2. Compute** (`ft_extract.c`, `ft_extract_num.c`, `ft_format.c`): the argument is taken with `va_arg` and turned into a `t_format`, which describes exactly what will be written:

```
prefix | value, length | precision_zeroes | width_zeroes | width_spaces
```

- `value` is the text of the argument: the string itself for `%s`, or the digits for numbers, written by `ft_utoa_base` into the fixed buffer `buf`.
- `prefix` is the sign (`-`, `+` or space) or `0x`/`0X`.
- `precision_zeroes` is the number of zeroes added by the precision, `width_zeroes` the number added by the `0` flag, and `width_spaces` the spaces that fill the rest of the width.

**3. Print** (`ft_print.c`, `ft_write.c`): the parts are written in this order:

```
right aligned:  [width_spaces][prefix][width_zeroes + precision_zeroes][value]
left aligned:   [prefix][precision_zeroes][value][width_spaces]
```

Each write adds to the character count. If a `write` fails, `ft_printf` stops and returns `-1`.

Invalid formats follow glibc:

- An unknown conversion such as `%k` is not a conversion: the `%` is written as text and the parsing continues from the next character.
- A `%` with nothing after it (`"abc%"`, `"%5"`) makes `ft_printf` return `-1`.
- A width or precision larger than `INT_MAX` makes `ft_printf` return `-1`.

### Justification

- **Two structures instead of printing while parsing:** `t_unit` holds what the format asks for, `t_format` holds what to write. All the flag rules are applied in one place, `calculate`, when building `t_format`: the `0` flag is ignored with `-` or with a precision, a precision of 0 on the value 0 prints no digit, and `#` adds no prefix to 0. The print step only writes counts of characters and does not need to know about flags. Adding a conversion means adding one `extract_` function without touching the printing.
- **A fixed buffer instead of `malloc`:** the longest value is a 64-bit pointer, 16 hexadecimal digits, so the digits always fit in `buf[16]`. Without `malloc`, there is no memory to free, no leak possible and no allocation failure to handle.
- **One conversion function for every base:** `%d`, `%u`, `%x`, `%X` and `%p` all use `ft_utoa_base` with a different digit string (`DEC_DIGITS`, `HEX_LOWER`, `HEX_UPPER`). It is recursive, so it writes the most significant digit first and the digits never need to be reversed.
- **Converting negative numbers to unsigned:** `%d` takes the absolute value in an `unsigned int`, and the sign goes to `prefix`. `-INT_MIN` overflows an `int` but not an `unsigned int`, so `INT_MIN` prints correctly. Keeping the sign apart from the digits also lets zeroes be inserted between them (`-0042`).
- **Writing directly with `write`:** the subject forbids implementing the buffer management of the original `printf`, so each part is written as soon as it is ready.

## Resources

- `man 3 printf`, `man 3 stdarg`, `man 2 write`
- The C standard (C99, section 7.19.6.1) for the exact rules of flags, width and precision
- glibc's `printf`, used as the reference to compare outputs and return values

AI was used:

- To review and rewrite the Makefile so it does not relink and switches cleanly between the mandatory and bonus parts.
- For testing: comparing the output and return value of `ft_printf` with `printf` on all conversions, flags and edge cases, and checking the behaviour of invalid formats against glibc.
- To check the project against the subject and the Norm before submission.
- To draft this README.
