#include "ft_printf.h"

void ft_to_hex(unsigned int n, char buf[50], int *i, enum BOOLEAN upper)
{
    if (n >= 16)
        ft_to_hex(n >> 4, buf, i, upper);
    int nibble = n & 15;
    if(nibble <= 9){
        buf[*i] = (char)(nibble + 48);
    }else{
        if(upper){
            buf[*i] = 'A' + (nibble - 10);
        }else{
            buf[*i] = 'a' + (nibble - 10);
        }
    }
    *i = (*i) + 1;
    buf[*i] = '\0';
}



