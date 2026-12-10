#include "ft_printf_bonus.h"

int	ft_atoi(const char **s)
{
	unsigned long	res;
	enum e_boolean	exist;

	res = 0;
	exist = FALSE;
	while (**s && (**s >= '0' && **s <= '9'))
	{
		exist = TRUE;
		if (res > (unsigned long)((INT_MAX) - (**s - 48)) / 10)
			return (NUM_ERROR);
		else
			res = (res * 10) + (**s - 48);
		(*s)++;
	}
	if (exist == FALSE)
		return (NUM_UNDEFINED);
	return (res);
}

void	itoatob(unsigned int u_n, char dest[50], int *i)
{
	char	c;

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
	}
}

void	ft_to_hex(unsigned int n, char buf[50], int *i, enum e_boolean upper)
{
	int	nibble;

	if (n >= 16)
		ft_to_hex(n >> 4, buf, i, upper);
	nibble = n & 15;
	if (nibble <= 9)
		buf[*i] = (char)(nibble + 48);
	else
	{
		if (upper)
			buf[*i] = 'A' + (nibble - 10);
		else
			buf[*i] = 'a' + (nibble - 10);
	}
	*i = (*i) + 1;
	buf[*i] = '\0';
}
