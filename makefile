# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: mlorenzo <mlorenzo@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/11/05 22:58:07 by martin            #+#    #+#              #
#    Updated: 2025/11/11 17:35:43 by mlorenzo         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

CC = cc

FLAGS = -Wall -Werror -Wextra

NAME = libftprintf.a

SRC = ft_printf.c\
		write_c.c\
		write_s.c\
		write_p.c\
		write_u.c\
		ft_putnbr.c\
		ft_strlen.c\
		print_hex.c\

OBJECT = ${SRC:.c=.o}

all: ${NAME}

.c.o : 
	${CC} ${FLAGS} -c $< -o ${<:.c=.o}

${NAME}: ${OBJECT} ${HEADERS}
	@ar rc ${NAME} ${OBJECT}
	@ranlib ${NAME}

clean:
	@rm -rf ${OBJECT} ${B_OBJECT}

fclean: clean
	@rm -rf ${NAME}

re : fclean all

.PHONY: all re clean fclean 
