#include "ft_printf.h"
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>


int main()
{
	signal(SIGXFSZ, SIG_IGN);
	setvbuf(stdout, NULL, _IONBF, 0);
	fprintf(stderr, "%d", ft_printf("%s", "The fool"));
}
