/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ftprintf.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbillonn <jbillonn@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 11:16:06 by jbillonn          #+#    #+#             */
/*   Updated: 2026/12/11 12:07:39 by jbillonn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include <stdarg.h>

int	putstr(char *str)
{
	int	len;

	len = strlen(str);
	write(1, str, len);
	return (len);
}

int	strlen(char *str)
{
	int	i;

	i = 0;
	while (str[i])
		i++;
	return (i);
}

char	*toupper(char *str)
{
	int	i;

	while (str[i])
	{
		if (str[i] >= 'a' && str[i] <= 'z')
			str[i] = str[i] - 'a' + 'A';
		i++;
	}
	return (str);
}

int	count_formats(char *str)
{
	int	i;

	i = 0;
	while (*str)
	{
		if (*str == '%')
			i++;
		str++;
		str++;
	}
	return (i);
}

int	putunsignedhexa(long nbr, int upper)
{
	const char	*base;
	int			count;

	count = 0;
	base = "0123456789abcdef";
	if (upper)
		base = "0123456789ABCDEF";
	if (nbr >= 16)
		count = putunsignedhexa(nbr / 16, upper);
	write(1, &base[nbr % 16], 1);
	return (count + 1);
}

int	puthexa(long nbr, int upper)
{
	int	total;

	if (nbr < 0)
	{
		write(1, '-', 1);
		total++;
		nbr *= -1;
	}
	total += putunsignedhexa(nbr, upper);
	return (total);
}

int	printformat(char f, va_list *formats)
{
	if (f == 'c')
		return (write(1, &va_arg(*formats, char), 1));
	else if (f == 's')
		return (putstr(va_arg(*formats, char *)));
	else if (f == 'p')
		return (putptr(va_arg(*formats, void *)));
	else if (f == 'd' || f == 'i')
		return (putnbr(va_arg(*formats, long)));
	else if (f == 'u')
		return (putunbr(va_arg(*formats, unsigned long)));
	else if (f == 'x')
		return (puthexa(va_arg(*formats, long), 0));
	else if (f == 'X')
		return (puthexa(va_arg(*formats, long), 1));
	else if (f == '%')
	{
		write(1, '%', 1);
		return (1);
	}
	return (0);
}

int	ft_printf(const char *str, ...)
{
	va_list	formats;
	int		c_formats;
	int		total;

	c_formats = count_formats(str);
	if (c_formats <= 0)
		return (putstr(str));
	total = 0;
	va_start(formats, count_formats(str));
	while (*str)
	{
		if (*str == '%')
		{
			str++;
			total += printformat(*str, &formats);
		}
		else
			write(1, *str, 1);
		str++;
	}
	va_end(formats);
	return (total);
}
