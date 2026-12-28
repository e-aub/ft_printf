*This project has been created as part of the 42 curriculum by ayouel-h.*

# ft_printf

## Description

The goal of this project is to recode `printf()` and learn how variadic functions work in C (`va_start`, `va_arg`, `va_end`).

`ft_printf` returns the number of characters printed, or `-1` on error. It is built as the static library `libftprintf.a`.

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

This script compares `printf` and `ft_printf` on the same formats:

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

Characters other than `%` are written as they are. Each `%` is handled in three steps:

1. **Parse** the format into a `t_unit`: flags, width, precision and conversion, read in that order.
2. **Compute** a `t_format` from the argument: the `value` to write, its `prefix` (sign or `0x`), and how many zeroes and spaces to add.
3. **Print** the parts in order:

```
right aligned:  [spaces][prefix][zeroes][value]
left aligned:   [prefix][zeroes][value][spaces]
```

Invalid formats behave like glibc: an unknown conversion (`%k`) is printed as text, and a `%` at the end of the string or a width larger than `INT_MAX` returns `-1`.

### Justification

- **Parsing in a fixed order:** the first version was a state machine. The format always comes in the same order, `%[flags][width][.precision]conversion`, so one function per part, called in that order, is simpler.
- **Computing before printing:** the first version printed while computing, and every flag became a special case in the printing code (zero padding with `-`, precision 0 on the value 0). Now `calculate` applies all the rules once, and printing only writes counts of characters.
- **One `prefix` string:** the sign and the `0x` were stored separately, with their lengths. They are always written at the same place, so a single string replaces them.
- **One `value` pointer:** it points either to the string argument or to `buf`, so printing does not depend on the conversion.
- **One conversion function:** `ft_utoa_base` replaces the separate decimal and hexadecimal functions, using a different digit string for each base.
- **A fixed buffer, no `malloc`:** the longest value is a 64-bit pointer, 16 hexadecimal digits, so `buf[16]` is enough. Nothing to free, nothing to leak.
- **Negative numbers as `unsigned int`:** the sign goes to `prefix`, so `INT_MIN` prints correctly and zeroes can go between the sign and the digits (`-0042`).

## Resources

- `man 3 printf`, `man 3 stdarg`, `man 2 write`
- The C standard (C99, section 7.19.6.1) for the exact rules of flags, width and precision
- glibc's `printf`, used as the reference to compare outputs and return values

AI was used:

- For testing: comparing the output and return value of `ft_printf` with `printf` on all conversions, flags and edge cases, and checking the behaviour of invalid formats against glibc.
- To check the project against the subject and the Norm before submission.
- To draft this README.
