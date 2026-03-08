/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   write_p.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlorenzo <mlorenzo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/05 22:58:15 by martin            #+#    #+#             */
/*   Updated: 2025/11/11 17:37:44 by mlorenzo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	print_p(unsigned long p)
{
	int	size;

	size = 0;
	if (p >= 16)
		size += print_p(p / 16);
	size += write_c("0123456789abcdef"[p % 16]);
	return (size);
}

int	write_p(void *list)
{
	if (!list)
		return (write(1, "(nil)", 5));
	write_s("0x");
	return (2 + print_p((unsigned long) list));
}
