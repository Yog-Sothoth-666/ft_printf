#include "ft_printf.h"
#include <stdio.h>
#include <stdlib.h>

int main()
{
	char he[] = "he";
	char *hel = "hel";
	char *hem = malloc(4);
	hem = "hem";
	printf("%d\n", ft_printf("%p\n", hem));
	printf("%d\n", printf("%p\n", hem));
}

