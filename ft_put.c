/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_put.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbillonn <jbillonn@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 20:52:25 by jbillonn          #+#    #+#             */
/*   Updated: 2026/12/13 21:11:11 by jbillonn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_putnbr(long n)
{
	int		i;
	char	c;

	if (n < 0)
	{
		write(1, "-", 1);
		return (ft_putnbr(n * -1) + 1);
	}
	i = 0;
	if (n > 9)
		i = ft_putnbr(n / 10);
	c = (n % 10) + '0';
	write(1, &c, 1);
	return (i + 1);
}

int	ft_putunbr(unsigned int nbr)
{
	int		i;
	char	c;

	i = 0;
	if (nbr > 9)
		i = ft_putunbr(nbr / 10);
	c = (nbr % 10) + '0';
	write(1, &c, 1);
	return (i + 1);
}

int	ft_putstr(char *str)
{
	int	len;

	if (!str)
		return (ft_putstr("(null)"));
	len = ft_strlen(str);
	write(1, str, len);
	return (len);
}

int	putunsignedhexa(unsigned long nbr, int upper)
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

int	ft_puthexa(unsigned long nbr, int upper)
{
	int	total;

	total = putunsignedhexa(nbr, upper);
	return (total);
}
