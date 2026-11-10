#include "ft_printf.h"
#include <stdio.h>

// %[flags][width][.precision][length]conversion

int main()
{
    {
        int res = printf("%4.c\n", 'a');

        printf("written: %d\n", res);
    }

    {
        int res = ft_printf("%4.c\n", 'a');

        printf("ft_written: %d\n", res);
    }
    // printf("%-10.3s\n", "abcde");

    // ft_printf("ABC%54.sEFG %-1.1d");
    // printf("%d\n", ft_printf("%d\n", 1));
    // const char *s = "541";
    // const char **p = &s;
    // printf("%d\n", ft_atoi(p));
}
