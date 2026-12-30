/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_text.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ousoumah <ousoumah@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/29 18:14:19 by ousoumah          #+#    #+#             */
/*   Updated: 2026/12/29 18:14:19 by ousoumah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_put_d(long neg)
{
	if (neg < 0)
	{
		ft_put_char('-');
		return (ft_itoa_b(-neg, "0123456789", 10) + 1);
	}
	else
		return (ft_itoa_b(neg, "0123456789", 10));
}

int	ft_put_s(char *nu)
{
	if (!nu)
	{
		ft_put_str("(null)");
		return (6);
	}
	return (ft_put_str(nu));
}

int	ft_put_p(unsigned long ni)
{
	if (!ni)
	{
		ft_put_str("(nil)");
		return (5);
	}
	ft_put_str("0x");
	return (ft_itoa_b(ni, "0123456789abcdef", 16) + 2);
}
