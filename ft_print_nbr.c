/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_nbr.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ousoumah <ousoumah@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/29 18:18:04 by ousoumah          #+#    #+#             */
/*   Updated: 2026/12/29 18:18:04 by ousoumah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

size_t	ft_put_char(char c)
{
	write(1, &c, 1);
	return (1);
}

size_t	ft_put_str(char *str)
{
	size_t	x;

	x = 0;
	while (str[x])
		x++;
	write(1, str, x);
	return (x);
}

int	get_nbr_len(unsigned long nb, int base_len)
{
	int	len;

	len = 0;
	if (nb == 0)
		len = 1;
	while (nb != 0)
	{
		nb = nb / base_len;
		len++;
	}
	return (len);
}

size_t	ft_itoa_b(unsigned long nb, char *base, int base_len)
{
	long	len;
	char	*str;

	len = get_nbr_len(nb, base_len);
	str = (char *)malloc(sizeof(char) * (len + 1));
	if (!str)
		return (0);
	str[len] = '\0';
	len--;
	if (nb == 0)
		str[0] = base[0];
	while (nb > 0)
	{
		str[len] = base[nb % base_len];
		nb = nb / base_len;
		len--;
	}
	len = ft_put_str(str);
	free(str);
	return (len);
}
