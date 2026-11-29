/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykhaldou <ykhaldou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 14:32:47 by ykhaldou          #+#    #+#             */
/*   Updated: 2026/11/29 14:06:59 by ykhaldou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_putchar(int c)
{
	return (write(1, &c, 1));
}

int ft_putstr(char *str)
{
    size_t  i;
    ssize_t ret;

    if (!str)
    {
        ret = write(1, "(null)", 6);
        if (ret != 6)
            return (-1);
        return (6);
    }
    i = 0;
    while (str[i])
        i++;
    ret = write(1, str, i);
    if (ret < 0 || (size_t)ret != i)
        return (-1);
    return (i);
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
	{
		ret = ft_putnbr(n / 10);
		if (ret == -1)
			return (-1);
		i += ret;
	}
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
	{
		ret = ft_putunbr(n / 10);
		if (ret == -1)
			return (-1);
		i += ret;
	}
	ret = ft_putchar('0' + n % 10);
	if (ret == -1)
		return (-1);
	i += ret;
	return (i);
}
