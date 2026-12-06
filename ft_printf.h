/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykhaldou <ykhaldou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 13:43:48 by ykhaldou          #+#    #+#             */
/*   Updated: 2026/12/06 11:32:25 by ykhaldou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <stdarg.h>
# include <unistd.h>

int	ft_printf(const char *format, ...);
int	ft_conversion(int c, va_list list);
int	ft_putchar(int c);
int	ft_putstr(char *str);
int	ft_putptr(unsigned long addr);
int	ft_putnbr(long n);
int	ft_putunbr(unsigned long n);
int	ft_puthex_lower(unsigned long n);
int	ft_puthex_upper(unsigned long n);

#endif
