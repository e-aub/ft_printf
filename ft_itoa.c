#include "ft_printf.h"

void itoatob(unsigned int u_n, char dest[50], int *i)
{
    char c;

    if (u_n <= 9)
    {
        c = u_n + 48;
        dest[*i] = c;
        *i = *i + 1;

    }
    else
    {
        itoatob(u_n / 10, dest, i);
        c = (u_n % 10) + 48;

        dest[*i] = c;
        *i = *i + 1;
        // dest[*i] = '\0';

    }
}
// void put_nbr(int *print_count, unsigned int u_n, enum Sign sign, t_unit *unit)
// {
//     if (sign == NEGATIVE)
//     {
//         if (write(1, "-", 1) == WRITE_ERR)
//         {
//             (*print_count) = WRITE_ERR;
//             return;
//         }
//         (*print_count)++;
//     }
//     else if (unit->show_sign && sign == POSITIVE)
//     {
//         if (write(1, "+", 1) == WRITE_ERR)
//         {
//             (*print_count) = WRITE_ERR;
//             return;
//         }
//         (*print_count)++;
//     }

//     // put_nbr_printer(print_count, u_n, unit->length);
// }

