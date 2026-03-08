/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlorenzo <mlorenzo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/05 22:57:59 by martin            #+#    #+#             */
/*   Updated: 2025/11/11 13:36:15 by mlorenzo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <stdarg.h>
# include <string.h>
# include <stdlib.h>
# include <unistd.h>

int		ft_printf(const char *str, ...);
int		write_c(char c);
int		write_s(const char *str);
int		write_p(void *ptr);
int		write_u(unsigned int n);
int		ft_putnbr(int n);
int		print_hex(unsigned int num, char format);
size_t	ft_strlen(const char *s);

#endif