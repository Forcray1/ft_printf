/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_hex.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlorenzo <mlorenzo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/05 22:58:10 by martin            #+#    #+#             */
/*   Updated: 2025/11/11 16:53:10 by mlorenzo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static char	ft_toupper(char c)
{
	if (c >= 'a' && c <= 'z')
		return (c - 32);
	return (c);
}

int	print_hex(unsigned int num, char format)
{
	char	*hex;
	char	c;
	int		size;

	hex = "0123456789abcdef";
	size = 0;
	if (num >= 16)
		size += print_hex(num / 16, format);
	c = hex[num % 16];
	if (format == 'X')
		c = ft_toupper(c);
	write(1, &c, 1);
	size++;
	return (size);
}
