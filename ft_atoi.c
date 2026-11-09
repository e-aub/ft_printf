#include "ft_printf.h"

int	ft_atoi(const char **s)
{
	unsigned long	res;

	res = 0;
	while (**s && (**s >= '0' && **s <= '9'))
	{	
		// printf("**s: %c\n", **s);

        if (res > ((INT_MAX) - (**s - 48)) / 10){
            return NUM_ERROR;
        }else
		{
			res = (res * 10) + (**s - 48);
		}
		(*s)++;
	}
	// printf("**s: %c\n", **s);

	// printf("res: %d\n", res);
	return (res);
}
