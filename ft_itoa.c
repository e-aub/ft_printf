#include "ft_printf.h"

size_t int_len(int n)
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
    return (size);
}

void convert(long l_n, char *res, size_t i)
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

void put_nbr_printer(int *print_count, unsigned int u_n, size_t limit)
{
    char c;

    if(limit == 0){
        return;
    }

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
        put_nbr_printer(print_count, u_n / 10, limit--);
        c = (u_n % 10) + 48;
        if (write(1, &c, 1) == WRITE_ERR)
        {
            (*print_count) = WRITE_ERR;
            return;
        };
        (*print_count)++;
    }
}

void put_nbr(int *print_count, unsigned int u_n, enum Sign sign, t_unit *unit)
{
    if (sign == NEGATIVE)
    {
        if (write(1, "-", 1) == WRITE_ERR)
        {
            (*print_count) = WRITE_ERR;
            return;
        }
        (*print_count)++;
    }
    else if (unit->show_sign && sign == POSITIVE)
    {
        if (write(1, "+", 1) == WRITE_ERR)
        {
            (*print_count) = WRITE_ERR;
            return;
        }
        (*print_count)++;
    }

    put_nbr_printer(print_count, u_n, unit->length);
}

