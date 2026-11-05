#include "ft_printf.h"
#include <stdlib.h>
#include <unistd.h>

// %[flags][width][.precision][length]conversion

// enum State{
//     Litteral,
//     Percentage,
//     Flag,
//     Width,
//     Precision,
//     Conversion
// };

int ft_printf(const char *s, ...)
{
    enum State state = Litteral;
    t_unit unit;

    unit.alt_form = 0;
    unit.conversion = -1;
    unit.left_align = 0;
    unit.precision = 0;
    unit.show_sign = 0;
    unit.space = 0;
    unit.width = 0;
    unit.zero_pad = 0;

    while (*s)
    {
        if (state == Conversion)
        {
            if (*s == 'c')
            {
                unit.conversion = SINGLE_CHAR;
            }
            else if (*s == 's')
            {
                unit.conversion = STRING;
            }
            else if (*s == 'p')
            {
                unit.conversion = POINTER;
            }
            else if (*s == 'd')
            {
                unit.conversion = DECIMAL;
            }
            else if (*s == 'i')
            {
                unit.conversion = INTEGER;
            }
            else if (*s == 'u')
            {
                unit.conversion = UNSIGNED;
            }
            else if (*s == 'X')
            {
                unit.conversion = UPPER_HEXA;
            }
            else if (*s == 'x')
            {
                unit.conversion = LOWER_HEXA;
            }
            else if (*s == '%')
            {
                unit.conversion = PERCENT;
            }
            else
            {
                state = Flag;
            }
        }
        else if (state == Precision)
        {
            int j = 0;
            while (s[j] && s[j] >= '0' && s[j] <= '9')
            {
                j++;
            }

            unit.precision = atoi(s);

            s = s + j;
            state = Conversion;
        }
        else if(state == Precision){
            int i = 0;
            while (s[i] && s[i] >= '0' && s[i] <= '9')
            {
                i++;
            }

            unit.precision = atoi(s);

            s = s + i;
        }
        else if (state == Flag)
        {
            if (*s == '-')
            {
                unit.left_align = 1;
            }
            else if (*s == '0')
            {
                unit.zero_pad = 1;
            }
            else if (*s == '+')
            {
                unit.show_sign = 1;
            }
            else if (*s == ' ')
            {
                unit.space = 1;
            }
            else if (*s == '#')
            {
                unit.alt_form = 1;
            }
            else
            {
                state = Width;
            }
        }
        if(state == Width){
            printf("\nc= %c\n", *s);

            if(*s == '.'){
                state = Precision;
            }else{
                int i = 0;
                while (s[i] && s[i] >= '0' && s[i] <= '9')
                {
                    i++;
                }
                int width = atoi(s);
                printf("------------------>:%c\n", width);
                unit.width = width;

                s = s + i;
                state = Conversion;
            }
        }
        else if (state == Litteral)
        {
            if (*s == '%')
            {
                state = Flag;
            }
            else
            {
                write(1, s, 1);
            }
        }

        s++;
    }

    printf("left_align: %d\nzero_pad: %d\nalt_form: %d\nshow_sign: %d\nspace: %d\nwidth: %d\nprecision: %d\nconversion: %d\n",
           unit.left_align, unit.zero_pad, unit.alt_form, unit.show_sign, unit.space, unit.width, unit.precision, unit.conversion);
}

// typedef struct s_unit
// {
//     int left_align;
//     int zero_pad;
//     int alt_form;
//     int show_sign;
//     int space;

//     int width;
//     int precision;

//     enum Conversion conversion;
// }