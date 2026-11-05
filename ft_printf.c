#include <printf.h>
#include <ft_printf.h>
#include <stdlib.h>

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

    while (*s)
    {
        if(state == Conversion){
            if(*s == 'c'){
                unit.conversion = SINGLE_CHAR;
            }else if(*s == 's'){
                unit.conversion = STRING;
            }else if(*s == 'p'){
                unit.conversion = POINTER;
            }else if(*s == 'd'){
                unit.conversion = DECIMAL;
            }else if(*s == 'i'){
                unit.conversion = INTEGER;
            }else if(*s == 'u'){
                unit.conversion = UNSIGNED;
            }else if(*s == 'X'){
                unit.conversion = UPPER_HEXA;
            }else if(*s == 'x'){
                unit.conversion = LOWER_HEXA;
            }else if(*s == 'c'){
                unit.conversion = SINGLE_CHAR;
            }
        }else if(state == Precision){
            int j = 0;
                while (s[j] && s[j] >= '0' && s[j] <= '9')
                {
                    j++;
                }

                unit.precision = atoi(s);

                s = s + j;
            state = Conversion;
        }else if (state == Width)
        {
            if (*s == '.')
            {
                state = Precision;
            }
            else
            {
                int i = 0;
                while (s[i] && s[i] >= '0' && s[i] <= '9')
                {
                    i++;
                }

                unit.width = atoi(s);

                s = s + i;
            }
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
        else if (state == Litteral)
        {
            if (*s == '%')
            {
                state = Percentage;
            }
        }
        else if (state == Percentage)
        {
            if (*s == '%')
            {
                unit.conversion = Percentage;
                state = Litteral;
            }
            else
            {
                state = Flag;
            }
        }

        // if(*s == '%'){
        //     if(state == Percentage){
        //         unit.conversion = Percentage;
        //     }else{
        //         state = Percentage;
        //     }
        // }else if()
        s++;
    }
}