#include "ft_printf.h"

int	ft_atoi(const char **s)
{
	unsigned long	res;

	res = 0;
	while (**s && (**s >= '0' && **s <= '9'))
	{
        if (res > ((INT_MAX) - (**s + 48)) / 10){
            return -1;
        }else
		{
			res = (res * 10) + (**s - 48);
		}
		*s++;
	}
	return (res);
}
