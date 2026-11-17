#include "ft_printf.h"

int	ft_atoi(const char **s)
{
	unsigned long	res;

	res = 0;
	enum BOOLEAN exist = FALSE; 
	while (**s && (**s >= '0' && **s <= '9'))
	{	
		exist = TRUE;
		// printf("**s: %c\n", **s);

        if (res > (unsigned long)((INT_MAX) - (**s - 48)) / 10){
            return NUM_ERROR;
        }else
		{
			res = (res * 10) + (**s - 48);
		}
		(*s)++;
	}
	// printf("**s: %c\n", **s);

	if(exist == FALSE){
		return NUM_UNDEFINED;
	}

	// printf("res: %d\n", res);
	return (res);
}
