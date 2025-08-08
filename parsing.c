#include "philosophers.h"

void	*ft_calloc(size_t nmemb, size_t size)
{
	void	*d;

	d = (void *)malloc(nmemb * size);
	if (d == NULL)
		return (NULL);
	ft_bzero(d, (nmemb * size));
	return (d);
}

void	the_char(char *str)
{
	int	i = 0;

	while (str[i])
	{
		if (!is_digit(str[i]) && !is_space(str[i]))
			error("error\n", NULL);
		i++;
	}
}

void	is_onlydigit(char *str)
{
	int	i;

	i = 0;
	while (is_space(str[i]))
		i++;
	while (str[i])
	{
		if (is_space(str[i]))
		{
			if (is_digit(str[i + 1]))
				error("Error\n", NULL);
		}
		i++;
	}
}

void	check_args(char *str)
{
	int	i;

	if (!str)
		error("Error\n", NULL);
	i = 0;
	while (str[i] && is_space(str[i]))
		i++;
	if (str[i] == '\0')
		error("Error\n", NULL);
	the_char(str);
	is_onlydigit(str);
}