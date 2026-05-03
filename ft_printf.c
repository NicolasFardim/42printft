/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nicolas <nicolas@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/03 15:05:13 by nicolas           #+#    #+#             */
/*   Updated: 2026/05/03 15:06:36 by nicolas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	find_format(const char *str)
{
	char	*check;
	char	*found;

	check = "cspdiuxX%";
	if (*str == '%')
	{
		found = ft_strchr(check, *(str + 1));
		if (found)
			return (*found);
	}
	return (0);
}

int	put_format(char format, va_list ap)
{
	int	len;

	len = 0;
	if (format == 'c')
		len += ft_putchar(va_arg(ap, int));
	if (format == 's')
		len += ft_putstr((char *)va_arg(ap, char *));
	if (format == 'd' || format == 'i')
		len += ft_putnbr(va_arg(ap, int));
	if (format == 'u')
		len += ft_putunbr(va_arg(ap, unsigned int));
	if (format == 'x' || format == 'X')
		len += ft_puthex(va_arg(ap, unsigned int), format);
	if (format == 'p')
		len += ft_putaddr(va_arg(ap, void *));
	if (format == '%')
		len += ft_putchar('%');
	return (len);
}

int	ft_printf(const char *str, ...)
{
	va_list	ap;
	int		format;
	int		len;

	len = 0;
	format = 0;
	va_start(ap, str);
	while (*str)
	{
		format = find_format(str);
		if (format)
		{
			len += put_format(format, ap);
			str++;
		}
		else
			len += ft_putchar(*str);
		str++;
	}
	va_end(ap);
	return (len);
}
