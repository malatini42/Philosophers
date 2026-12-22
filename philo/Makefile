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

%.o: %.c include/philosophers.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -I./include -c $< -o $@

clean:
	$(RM) $(OBJ) tests/fault_init.o tests/fault_threads.o

fclean: clean
	$(RM) $(NAME) tests/test_philo tests/test_state tests/test_faults

re: fclean all

bonus: all

tests/fault_init.o: srcs/init.c include/philosophers.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -I./include -Dpthread_mutex_init=test_init \
		-Dpthread_mutex_destroy=test_destroy -c $< -o $@

tests/fault_threads.o: srcs/philosophers.c include/philosophers.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -I./include -Dpthread_create=test_create \
		-Dpthread_join=test_join -Dpthread_mutex_destroy=test_destroy -c $< -o $@

tests/test_faults: tests/test_faults.c tests/test_fault_main.c tests/test_faults.h \
		tests/fault_init.o tests/fault_threads.o \
		$(filter-out srcs/main.o srcs/init.o srcs/philosophers.o,$(OBJ))
	$(CC) $(CPPFLAGS) $(CFLAGS) -I./include $(filter-out %.h,$^) $(LDFLAGS) $(LDLIBS) -o $@

test: all tests/test_faults
	$(CC) $(CPPFLAGS) $(CFLAGS) -I./include tests/test_philo.c srcs/atoi.c -o tests/test_philo
	./tests/test_philo
	$(RM) tests/test_philo
	$(CC) $(CPPFLAGS) $(CFLAGS) -I./include tests/test_state.c \
		$(filter-out srcs/main.o,$(OBJ)) $(LDFLAGS) $(LDLIBS) -o tests/test_state
	$(PYTHON) tests/test_simulation.py ./$(NAME)
	$(RM) tests/test_state tests/test_faults

.PHONY: all clean fclean re bonus test
