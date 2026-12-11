#include "ft_printf_bonus.h"

t_boolean	pad(int *print_count, int count, char with)
{
	int	i;

	i = 0;
	if (count <= 0)
		return (TRUE);
	while (i < count)
	{
		if (write(1, &with, 1) == -1)
			return (FALSE);
		(*print_count)++;
		i++;
	}
	return (TRUE);
}

t_boolean	put_str_n(int *print_count, char *s, int length)
{
	int	i;

	i = 0;
	while (i < length)
	{
		if (write(1, &s[i], 1) == -1)
			return (FALSE);
		(*print_count)++;
		i++;
	}
	return (TRUE);
}
