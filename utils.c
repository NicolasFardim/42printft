/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nicolas <nicolas@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/28 19:50:08 by nicolas           #+#    #+#             */
/*   Updated: 2026/05/03 15:09:26 by nicolas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_putchar(char c)
{
	return (write(1, &c, 1));
}

int	ft_putstr(char *s)
{
	int	len;

	if (!s)
		return (ft_putstr("(null)"));
	len = 0;
	while (s[len])
	{
		ft_putchar(s[len]);
		len++;
	}
	return (len);
}

int	ft_putnbr(int n)
{
	long	number;
	int		len;
	int		div;

	number = n;
	div = 1;
	len = 1;
	if (number < 0)
	{
		ft_putchar('-');
		number = -number;
		len++;
	}
	while (number / div > 9)
	{
		div *= 10;
		len++;
	}
	while (div > 0)
	{
		ft_putchar((number / div) % 10 + '0');
		div /= 10;
	}
	return (len);
}

int	ft_putunbr(unsigned int n)
{
	unsigned long	number;
	int				len;
	int				div;

	number = n;
	div = 1;
	len = 1;
	while (number / div > 9)
	{
		div *= 10;
		len++;
	}
	while (div > 0)
	{
		ft_putchar((number / div) % 10 + '0');
		div /= 10;
	}
	return (len);
}

char	*ft_strchr(const char *s, int c)
{
	int	i;

	i = 0;
	if (!s)
		return (NULL);
	while (s[i])
	{
		if (s[i] == (char)c)
			return ((char *)&s[i]);
		i++;
	}
	if ((char)c == '\0')
		return ((char *)&s[i]);
	return (NULL);
}
