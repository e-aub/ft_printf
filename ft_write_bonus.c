#include "ft_printf_bonus.h"

int	pad(int *print_count, int count, char with)
{
	int	i;

	i = 0;
	if (count <= 0)
		return (0);
	while (i < count)
	{
		if (write(1, &with, 1) == WRITE_ERR)
			return (-1);
		(*print_count)++;
		i++;
	}
	return (0);
}

int	put_str_n(int *print_count, char *s, int length)
{
	int	i;

	i = 0;
	while (i < length)
	{
		if ((write(1, &s[i], 1) == WRITE_ERR))
			return (WRITE_ERR);
		(*print_count)++;
		i++;
	}
	return (0);
}
