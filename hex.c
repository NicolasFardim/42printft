/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hex.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nicolas <nicolas@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/03 15:04:52 by nicolas           #+#    #+#             */
/*   Updated: 2026/05/03 15:10:08 by nicolas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_puthex(unsigned int n, char hexcase)
{
	char			*hex;
	unsigned int	div;
	int				len;

	if (hexcase == 'x')
		hex = "0123456789abcdef";
	else if (hexcase == 'X')
		hex = "0123456789ABCDEF";
	else
		return (0);
	len = 1;
	div = 1;
	while (n / div > 15)
	{
		div *= 16;
		len++;
	}
	while (div > 0)
	{
		ft_putchar(hex[(n / div) % 16]);
		div /= 16;
	}
	return (len);
}

int	ft_putaddr(void *ptr)
{
	char			*hex;
	unsigned long	div;
	unsigned long	address;
	int				len;

	if (!ptr)
		return (ft_putstr("(nil)"));
	len = ft_putstr("0x") + 1;
	hex = "0123456789abcdef";
	div = 1;
	address = (unsigned long)ptr;
	while (address / div > 15)
	{
		div *= 16;
		len++;
	}
	while (div > 0)
	{
		ft_putchar(hex[(address / div) % 16]);
		div /= 16;
	}
	return (len);
}
