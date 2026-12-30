/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ousoumah <ousoumah@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/27 21:32:23 by ousoumah          #+#    #+#             */
/*   Updated: 2026/12/27 21:32:23 by ousoumah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_letter(char c, va_list *arg)
{
	if ((c == 'd') || (c == 'i'))
		return (ft_put_d(va_arg(*arg, int)));
	if (c == 's')
		return (ft_put_s(va_arg(*arg, char *)));
	if (c == 'u')
		return (ft_itoa_b(va_arg(*arg, unsigned int), "0123456789", 10));
	if (c == 'c')
		return (ft_put_char((char)va_arg(*arg, int)));
	if (c == '%')
		return (ft_put_char('%'));
	if (c == 'x')
		return (ft_itoa_b(va_arg(*arg, unsigned int), "0123456789abcdef", 16));
	if (c == 'X')
		return (ft_itoa_b(va_arg(*arg, unsigned int), "0123456789ABCDEF", 16));
	if (c == 'p')
		return (ft_put_p((unsigned long)va_arg(*arg, void *)));
	ft_put_char('%');
	ft_put_char(c);
	return (2);
}

int	ft_printf(const char *format, ...)
{
	va_list	arg;
	int		i;
	long	x;

	i = 0;
	x = 0;
	va_start(arg, format);
	while (format[x])
	{
		if ((format[x] == '%') && (format[x + 1]))
		{
			i += ft_letter(format[x + 1], &arg);
			x += 2;
		}
		else
		{
			ft_put_char(format[x]);
			i++;
			x++;
		}
	}
	va_end(arg);
	return (i);
}
