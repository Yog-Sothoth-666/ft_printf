/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykhaldou <ykhaldou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 14:32:47 by ykhaldou          #+#    #+#             */
/*   Updated: 2026/11/29 10:06:51 by ykhaldou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_putchar(int c)
{
	return (write(1, &c, 1));
}

int	ft_putstr(char *str)
{
	ssize_t	i;

	if (!str)
		return (write(1, "(null)", 6));
	i = 0;
	while (str[i])
		i++;
	return (write(1, str, i));
}

int	ft_putnbr(long n)
{
	ssize_t	i;
	ssize_t	ret;

	i = 0;
	if (n < 0)
	{
		n = -n;
		ret = ft_putchar('-');
		if (ret == -1)
			return (-1);
		i += ret;
	}
	if (n >= 10)
		i += ft_putnbr(n / 10);
	ret = ft_putchar('0' + n % 10);
	if (ret == -1)
		return (-1);
	i += ret;
	return (i);
}

int	ft_putunbr(unsigned long n)
{
	ssize_t	i;
	ssize_t	ret;

	i = 0;
	if (n >= 10)
		i += ft_putunbr(n / 10);
	ret = ft_putchar('0' + n % 10);
	if (ret == -1)
		return (-1);
	i += ret;
	return (i);
}
