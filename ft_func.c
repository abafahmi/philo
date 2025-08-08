#include "philosophers.h"

int	is_space(int c)
{
	return (c == ' ' || c == '\t');
}

int	is_digit(int c)
{
	return (c >= '0' && c <= '9');
}

void	ft_putstr_fd(char *s, int fd)
{
	int	i;

	i = 0;
	if (!s)
		return ;
	while (s[i])
	{
		write(fd, &s[i], 1);
		i++;
	}
}

int	ft_atoi(const char *nptr)
{
	int	i;
	int	s;
	int	r;

	i = 0;
	s = 1;
	r = 0;
	while ((nptr[i] >= 9 && nptr[i] <= 13) || nptr[i] == 32)
		i++;
	if (nptr[i] == '-')
	{
		s *= -1;
		i++;
	}
	else if (nptr[i] == '+')
		i++;
	while (is_digit(nptr[i]))
	{
		r = r * 10 + (nptr[i] - '0');
		i++;
	}
	return (r * s);
}

void	ft_bzero(void *s, size_t n)
{
	char	*str ;
	size_t	i;

	str = s;
	i = 0;
	while (i < n)
	{
		str[i] = 0;
		i++;
	}
}