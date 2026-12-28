*This project has been created as part of the 42 curriculum by ayouel-h.*

# ft_printf

## Description

This project recodes `printf()` to learn how variadic functions work in C (`va_start`, `va_arg`, `va_end`) and how `printf` works.

`ft_printf` returns the number of characters it printed, or `-1` on error. `make` builds it into the static library `libftprintf.a`.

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

For the mandatory part, run `make` and include `ft_printf.h` instead, though both parts have the same code: the subject requires the bonus in separate `_bonus` files.

## Algorithm

### Explanation

`ft_printf` writes every character except `%` as it is. For each `%`, it goes through three steps:

1. **Parse:** `parse_unit` reads the flags, width, precision and conversion into a `t_unit`, in that order.
2. **Compute:** `init_format` takes the argument and fills a `t_format` with the `value` to write, its `prefix` (sign or `0x`), and the number of zeroes and spaces to add.
3. **Print:** `print` writes the parts in this order:

```
right aligned:  [spaces][prefix][zeroes][value]
left aligned:   [prefix][zeroes][value][spaces]
```

Invalid formats follow glibc: `%k` prints as text, and a `%` at the end of the string or a width above `INT_MAX` returns `-1`.

### Justification

- **Parsing in a fixed order:** my first version was a state machine. The format follows `%[flags][width][.precision]conversion`, so I replaced it with one function per part, called in that order.
- **Computing before printing:** my first version printed while computing, so each flag added a special case to the printing code, like zero padding with `-` or precision 0 on the value 0. Now `calculate` applies the rules once, and `print` only writes counts of characters.
- **One `prefix` string:** I stored the sign and the `0x` separately, each with its length. Both go in the same place, so one string holds either.
- **One `value` pointer:** `value` points to the string argument or to `buf`, so `print` writes the same way for every conversion.
- **One conversion function:** `ft_utoa_base` replaced my separate decimal and hexadecimal functions. It takes the digits of the base as a parameter.
- **A fixed buffer, no `malloc`:** a 64-bit pointer, the longest value, takes 16 hexadecimal digits, so `buf[16]` holds any number and nothing needs freeing.
- **Sign apart from the digits:** the sign goes to `prefix`, so `print` can put zeroes between the sign and the digits (`-0042`).

## Resources

- `man 3 printf`, `man 3 stdarg`, `man 2 write`
- The C standard (C99, section 7.19.6.1) for the rules of flags, width and precision
- glibc's `printf`, my reference for outputs and return values

I used AI:

- For testing: comparing the output and return value of `ft_printf` with `printf` on all conversions, flags and edge cases, and checking invalid formats against glibc.
- To check the project against the subject and the Norm before submission.
- To draft this README.
