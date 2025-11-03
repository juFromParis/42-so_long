/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/01 16:34:34 by jderachi          #+#    #+#             */
/*   Updated: 2025/10/22 17:29:00 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/ft_printf.h"

int	check_conv(char c, va_list params)
{
	if (c == 'c')
		return (ft_putchar(va_arg(params, int)));
	if (c == 's')
		return (ft_putstr(va_arg(params, char *)));
	if (c == 'd' || c == 'i')
		return (ft_putnbr(va_arg(params, int)));
	if (c == '%')
		return (ft_putchar('%'));
	return (0);
}

int	check_for_percent(const char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] != '%')
			return (0);
		i++;
	}
	if (i <= 2)
		return (0);
	if (i % 2 == 0)
		return (0);
	return (1);
}

int	ft_printf(const char *str, ...)
{
	size_t	count;
	size_t	i;
	va_list	params;

	if (!str)
		return (-1);
	va_start(params, str);
	count = 0;
	i = 0;
	while (str[i])
	{
		if (str[i] == '%')
		{
			i++;
			count = count + check_conv(str[i], params);
		}
		else
			count = count + ft_putchar(str[i]);
		i++;
	}
	va_end(params);
	if (check_for_percent(str) == 1)
		count = -1;
	return (count);
}
