#include "ft_printf.h"
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

int	main(int argc, char **argv)
{
	int	value_r = 0;
	int	myvalue_r = 0;
	int	v = atoi(argv[1]);

	// COPY
	printf("ft_printf:\n");
	myvalue_r = ft_printf("%u", UINT_MAX);
	// ORIGINAL
	printf("\n\nprintf:\n");
	value_r = printf("%u", UINT_MAX);
	printf("\n\n");

	// return values
	printf("return value printf:    %d\n", value_r);
	printf("return value ft_printf: %d\n", myvalue_r);
	return (0);
}
