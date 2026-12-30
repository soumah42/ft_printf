/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ousoumah <ousoumah@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/29 18:58:16 by ousoumah          #+#    #+#             */
/*   Updated: 2026/12/29 18:58:16 by ousoumah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <unistd.h>
# include <stdlib.h>
# include <stdarg.h>

int		ft_printf(const char *format, ...);
int		ft_letter(char c, va_list *arg);
size_t	ft_put_char(char c);
size_t	ft_put_str(char *str);
int		get_nbr_len(unsigned long nb, int base_len);
size_t	ft_itoa_b(unsigned long nb, char *base, int base_len);
int		ft_put_d(long neg);
int		ft_put_s(char *nu);
int		ft_put_p(unsigned long ni);

#endif
