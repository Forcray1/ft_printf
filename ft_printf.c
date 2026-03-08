/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlorenzo <mlorenzo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/05 08:30:05 by mlorenzo          #+#    #+#             */
/*   Updated: 2025/11/11 17:38:02 by mlorenzo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	write_arg(va_list *list, char c)
{
	if (c == 'c')
		return (write_c((char) va_arg(*list, int)));
	else if (c == 's')
		return (write_s(va_arg(*list, const char *)));
	else if (c == 'p')
		return (write_p(va_arg(*list, void *)));
	else if (c == 'd' || c == 'i')
		return (ft_putnbr(va_arg(*list, int)));
	else if (c == 'u')
		return (write_u(va_arg(*list, unsigned int)));
	else if (c == 'x')
		return (print_hex(va_arg(*list, unsigned int), 'x'));
	else if (c == 'X')
		return (print_hex(va_arg(*list, unsigned int), 'X'));
	else if (c == '%')
		return (write(1, "%", 1));
	else
		return (0);
}

int	ft_printf(const char *s, ...)
{
	va_list	list;
	int		size;

	size = 0;
	va_start(list, s);
	while (*s)
	{
		if (*s == '%' && *(s + 1))
		{
			size += write_arg(&list, *(s + 1));
			s += 2;
		}
		else
		{
			write(1, s, 1);
			size++;
			s++;
		}
	}
	va_end(list);
	return (size);
}

/* #include <stdio.h> 
#include <limits.h>

int main(int argc, char **argv)
{
	(void)argc;

	printf("\n\n TEST POUR S\n\n");
	
	ft_printf("ft_printf taille returned: %d\n", ft_printf("%s\n", argv[1]));
	printf("printf taille returned: %d\n", printf("%s\n", argv[1]));

    printf("\n\n TEST POUR D\n\n");

	ft_printf("ft_printf taille returned: %d\n", ft_printf("%d\n",
	atoi(argv[2])));
	printf("ft_printf taille returned: %d\n", printf("%d\n", atoi(argv[2])));

    printf("\n\n TEST POUR I\n\n");
	
	ft_printf("ft_printf taille returned: %d\n", ft_printf("%i\n",
	atoi(argv[3])));
	printf("printf taille returned: %d\n", printf("%i\n", atoi(argv[3])));

	printf("\n\n TEST POUR P\n\n");
	
	ft_printf("ft_printf taille returned: %d\n",
	    ft_printf("c'est du bon boulot %p\n", &argv[4]));
	printf("printf taille returned: %d\n",
	    printf("c'est du bon boulot %p\n", &argv[4]));

	printf("\n\n TEST POUR C\n\n");

	ft_printf("ft_printf taille returned: %d\n", ft_printf("%c\n", argv[6][0]));
	printf("printf taille returned: %d\n", printf("%c\n", argv[6][0]));

	printf("\n\n TEST POUR U\n\n");
	
	ft_printf("ft_printf taille returned: %x\n",
	    ft_printf("%u\n", UINT_MAX + 1));
	printf("printf taille returned: %x\n",
	    printf("%u\n", UINT_MAX + 1));

	printf("\n\n TEST POUR x\n\n");
	
	ft_printf("ft_printf taille returned: %x\n",
	    ft_printf("%x\n", UINT_MAX + 1));
	printf("printf taille returned: %x\n",
	    printf("%x\n",  UINT_MAX + 1));

	printf("\n\n TEST POUR X\n\n");
	
	ft_printf("ft_printf taille returned: %X\n",
	    ft_printf("%X\n", UINT_MAX + 1));
	printf("printf taille returned: %X\n",
	    printf("%X\n",  UINT_MAX + 1));

	printf("\n\n TEST POUR %%\n\n");
	
	ft_printf("ft_printf taille returned: %X\n",
	    ft_printf("%% coucou les loulous de la street\n"));
	printf("printf taille returned: %X\n",
	    printf("%% coucou les loulous de la street\n"));
	return (0);
} */

/* #include <stdio.h>

int main()
{
	char *test = NULL;

	ft_printf("ft_printf taille returned: %d\n",
	    ft_printf("%p\n", test));
	printf("printf taille returned: %d\n",
	    printf("%p\n", test));
} */