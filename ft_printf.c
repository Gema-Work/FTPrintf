/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbillonn <jbillonn@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 11:16:06 by jbillonn          #+#    #+#             */
/*   Updated: 2026/12/13 21:10:40 by jbillonn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	count_formats(char *str)
{
	int	i;

	i = 0;
	while (*str)
	{
		if (*str == '%')
		{
			str++;
			i++;
		}
		str++;
	}
	return (i);
}

int	ft_putptr(void *p)
{
	if (!p)
		return (ft_putstr("(nil)"));
	ft_putstr("0x");
	return (ft_puthexa((unsigned long)p, 0) + 2);
}

int	printformat(char f, va_list *formats)
{
	if (f == 'c')
	{
		f = va_arg(*formats, int);
		return (write(1, &f, 1));
	}
	else if (f == 's')
		return (ft_putstr(va_arg(*formats, char *)));
	else if (f == 'p')
		return (ft_putptr(va_arg(*formats, void *)));
	else if (f == 'd' || f == 'i')
		return (ft_putnbr(va_arg(*formats, int)));
	else if (f == 'u')
		return (ft_putunbr(va_arg(*formats, unsigned int)));
	else if (f == 'x')
		return (ft_puthexa(va_arg(*formats, unsigned int), 0));
	else if (f == 'X')
		return (ft_puthexa(va_arg(*formats, unsigned int), 1));
	else if (f == '%')
		return (write(1, "%", 1));
	return (0);
}

int	ft_printf(const char *str, ...)
{
	va_list	formats;
	int		c_formats;
	int		total;

	c_formats = count_formats((char *)str);
	if (c_formats <= 0)
		return (ft_putstr((char *)str));
	total = 0;
	va_start(formats, str);
	while (*str)
	{
		if (*str == '%')
		{
			str++;
			total += printformat(*str, &formats);
		}
		else
			total += write(1, &*str, 1);
		if (*str == '\0')
			break ;
		str++;
	}
	va_end(formats);
	return (total);
}
/*
#include "stdio.h"

int	main(void)
{
	int	num;
	int	*p;

	p = &num;
	ft_printf("\n## PARTIE 1\n");
	ft_printf("(ftprintf) NUMBER: %d\n\tNUMBER: %i\n", 42, 42);
	printf("(printf) NUMBER: %d\n\tNUMBER: %i\n", 42, 42);
	ft_printf("(ftprintf) UNSIGNED INT: %u\n", 42);
	printf("(printf) UNSIGNED INT: %u\n", 42);
	ft_printf("(ftprintf) CHAR: %c\n\tSTRING: %s\n", 'f', "myStrInG");
	printf("(printf) CHAR: %c\n\tSTRING: %s\n", 'f', "myStrInG");
	ft_printf("(ftprintf) HEXA: %x\n\tUPPER HEXA: %X\n", 42, 42);
	printf("(printf) HEXA: %x\n\tUPPER HEXA: %X\n", 42, 42);
	ft_printf("(ftprintf) POINTER: %p\n\tPOINTER: %p\n", 
	(void *)&num, (void *)p);
	printf("(printf) POINTER: %p\n\tPOINTER: %p\n", 
	(void *)&num, (void *)p);

	ft_printf("\n## PARTIE 2\n");
	ft_printf("(ftprintf) NEGATIF VIA %%u: %u\n", -42);
	printf("(printf) NEGATIF VIA %%u: %u\n", -42);
	ft_printf("(ftprintf) NEGATIF VIA %%d: %d\n", -42);
	printf("(printf) NEGATIF VIA %%d: %d\n", -42);
	ft_printf("(ftprintf) NEGATIF VIA %%x: %x\n", -42);
	printf("(printf) NEGATIF VIA %%x: %x\n", -42);

	ft_printf("\n## PARTIE 3\n");
	ft_printf("(ftprintf) NULL VIA %%s: %s\n", "");
	printf("(printf) NULL VIA %%s: %s\n", "");
	ft_printf("(ftprintf) NULL VIA %%p: %p\n", NULL);
	printf("(printf) NULL VIA %%p: %p\n", NULL);
	return (0);
}*/
