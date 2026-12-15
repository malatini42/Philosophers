# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: mahautlatinis <mahautlatinis@student.42    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2021/06/29 14:14:41 by malatini          #+#    #+#              #
#    Updated: 2023/10/13 18:50:43 by mahautlatin      ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME	=	philo
CC		?=	cc
CPPFLAGS	?=	-D_DEFAULT_SOURCE
CFLAGS	?=	-Wall -Wextra -Werror -std=c11
LDFLAGS	?=
LDLIBS	?=	-pthread
PYTHON	?=	python3
RM		?=	rm -f

SRC		=	srcs/main.c \
			srcs/philosophers.c \
			srcs/atoi.c \
			srcs/print.c \
			srcs/routine.c \
			srcs/state.c \
			srcs/monitor.c \
			srcs/check_args.c \
			srcs/timer.c \
			srcs/init.c
OBJ		=	$(SRC:.c=.o)

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(LDFLAGS) -o $@ $(OBJ) $(LDLIBS)

%.o: %.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -I./include -c $< -o $@

clean:
	$(RM) $(OBJ)

fclean: clean
	$(RM) $(NAME)

re: fclean all

bonus: all

test: all
	$(CC) $(CPPFLAGS) $(CFLAGS) -I./include tests/test_philo.c srcs/atoi.c -o tests/test_philo
	./tests/test_philo
	$(RM) tests/test_philo
	$(PYTHON) tests/test_simulation.py ./$(NAME)

.PHONY: all clean fclean re bonus test
