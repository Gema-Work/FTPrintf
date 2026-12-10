/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ftprintf.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbillonn <jbillonn@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 11:16:06 by jbillonn          #+#    #+#             */
/*   Updated: 2026/12/10 16:30:43 by jbillonn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>

int	putstr(formats)
{
	
}

int	strlen(char *str)
{
	int	i;

	i = 0;
	while (str[i])
		i++;
	return (i);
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

int	printformat(char f, va_list formats)
{
	if (f == 'c')
	{
		write(1, &va_arg(formats, char), 1);
		return (1);
	}
	else if (f == 's')
		return (putstr(formats));
	else if (f == 'p')
		return (putptr());
	else if (f == 'd' || f == 'i')
		return (putnbr());
	else if (f == 'u')
		return (putunbr());
	else if (f == 'x')
		return (puthexa());
	else if (f == 'X')
		return (putuphexa());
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
	int	c_formats;
	int	total;

	c_formats = count_formats(str);
	if (c_formats <= 0)
	{
		total = strlen(str);
		write(1, &str, total);
		return (total);
	}
	total = 0;
	va_start(formats, count_formats(str));
	while (*str)
	{
		if (*str == '%')
		{
			str++;
			total += printformat(*str, formats);
		}
		else
			write(1, *str, 1);
		str++;
	}
	va_end(formats);
	return (total);
}
