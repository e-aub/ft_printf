#include "ft_printf.h"

void c_cpy(char c, char *s)
{
    if (!s)
    {
        return;
    }

    s[0] = c;
    s[1] = '\0';
}


int max_of(int a, int b)
{
    if (a > b)
    {
        return a;
    }
    return b;
}

int min_of(int a, int b)
{
    if (a < b)
    {
        return a;
    }
    return b;
}

size_t ft_strlen(const char *s)
{
    size_t length;

    length = 0;
    while (*s)
    {
        s++;
        length++;
    }
    return (length);
}