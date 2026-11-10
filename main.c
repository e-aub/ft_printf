#include "ft_printf.h"
#include <stdio.h>

// %[flags][width][.precision][length]conversion

int main()
{
    // {

    //     ft_printf("|%c|\n", 'A');
    //     ft_printf("|%5c|\n", 'A');
    //     ft_printf("|%-5c|\n", 'A');
    //     ft_printf("|%0c|\n", 'A');
    //     ft_printf("|%.5c|\n", 'A');
    //     ft_printf("|%5c|\n", '\0');
    //     ft_printf("A%cB\n", '\0');
    // }

    char *s = "|%10.6d|\n";
    int n = 6666;
    {
        int res = printf(s, n);

        printf("written: %d\n", res);
    }

    {
        int res = ft_printf(s, n);

        printf("ft_written: %d\n", res);
    }
    // printf("%-10.3s\n", "abcde");

    // ft_printf("ABC%54.sEFG %-1.1d");
    // printf("%d\n", ft_printf("%d\n", 1));
    // const char *s = "541";
    // const char **p = &s;
    // printf("%d\n", ft_atoi(p));
}
