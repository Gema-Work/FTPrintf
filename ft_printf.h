/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbillonn <jbillonn@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 21:27:41 by jbillonn          #+#    #+#             */
/*   Updated: 2026/12/13 21:28:19 by jbillonn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <stdarg.h>
# include <unistd.h>

int		count_formats(char *str);
int		ft_putptr(void *p);
int		printformat(char f, va_list *formats);
int		ft_printf(const char *str, ...);
int		ft_putnbr(long n);
int		ft_putunbr(unsigned int nbr);
int		ft_putstr(char *str);
int		putunsignedhexa(unsigned long nbr, int upper);
int		ft_puthexa(unsigned long nbr, int upper);
int		ft_strlen(char *str);
char	*ft_toupper(char *str);

#endif
