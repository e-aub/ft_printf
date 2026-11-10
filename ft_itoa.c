#include "ft_printf.h"

static size_t calculate_size(unsigned int n)
{
    size_t size;

    size = 0;
    if (n <= 0)
        size++;
    while (n != 0)
    {
        n /= 10;
        size++;
    }
    return (size + 1);
}

static void convert(long l_n, char *res, size_t i)
{
    if (l_n < 0)
    {
        res[0] = '-';
        l_n = -l_n;
    }
    if (l_n == 0)
        res[i] = '0';
    while (l_n > 0)
    {
        res[i] = (l_n % 10) + '0';
        l_n /= 10;
        if (i == 0)
            break;
        i--;
    }
}

static void put_nbr(int *print_count, unsigned int u_n)
{
    char c;

    if (u_n >= 0 && u_n <= 9)
    {
        c = u_n + 48;
        if (write(1, &c, 1) == WRITE_ERR)
        {
            (*print_count) = WRITE_ERR;
            return;
        };
        (*print_count)++;
    }
    else
    {
        put_nbr(print_count, u_n / 10);
        c = (u_n % 10) + 48;
        if (write(1, &c, 1) == WRITE_ERR)
        {
            (*print_count) = WRITE_ERR;
            return;
        };
        (*print_count)++;
    }
}
