#include "ft_printf.h"

int	ft_puthex(unsigned int n, char hexcase)
{
	char			*hex;
	unsigned int	div;
	int				len;


	if (hexcase == 'x')
		hex = "0123456789abcdef";
	else if (hexcase == 'X')
		hex = "0123456789ABCEDF";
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

int		ft_putaddr(void *ptr)
{
	char			*hex;
	unsigned long	div;
	int				len;

	if (!ptr)
		return (ft_putstr("(nil)"));
	len = 1;
	hex = "0123456789abcdef";
	div = 1;
	len +=ft_putstr("0x");
	while ((unsigned long)ptr / div > 15)
	{
		div *= 16;
		len++;
	}
	while (div > 0)
	{
		ft_putchar(hex[((unsigned long)ptr / div) % 16]);
		div /= 16;
	}
	return (len);
}
