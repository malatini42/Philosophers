/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosophers.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahautlatinis <mahautlatinis@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/06/29 17:37:13 by malatini          #+#    #+#             */
/*   Updated: 2023/10/13 18:34:08 by mahautlatin      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILOSOPHERS_H
# define PHILOSOPHERS_H

# include <pthread.h>
# include <stdbool.h>
# include <stdio.h>
# include <stdlib.h>
# include <time.h>
# include <unistd.h>

# define MAX_PHILOS 200

typedef struct s_mem	t_mem;

typedef struct s_philo
{
	int				id;
	pthread_mutex_t	*first_fork;
	pthread_mutex_t	*second_fork;
	unsigned long	last_time_eat;
	unsigned int	meals_eaten;
	t_mem			*mem;
}				t_philo;

struct s_mem
{
	int					number_of_philosophers;
	unsigned long		time_to_die;
	unsigned long		t_to_eat;
	unsigned long		time_to_sleep;
	unsigned int		meal_limit;
	unsigned long long	time_first;
	bool				stop;
	t_philo				tab_philos[MAX_PHILOS];
	pthread_t			philos_threads[MAX_PHILOS];
	pthread_mutex_t		forks_mutex[MAX_PHILOS];
	pthread_mutex_t		state_protect;
};

int					init_args(int argc, char **argv, t_mem *mem);
int					check_args(t_mem *mem);
int					save_args(int argc, char **argv, t_mem *mem);
long				ft_atoi(char *str);
int					init_simulation(t_mem *mem);
void				destroy_forks(t_mem *mem, int count);
int					manage_threads(t_mem *mem);
void				manage_only_one_philo(t_mem *mem);
void				*give_actions(void *arg);
bool				is_running(t_mem *mem);
bool				print_status(t_philo *philo, char *message);
bool				start_meal(t_philo *philo, unsigned long *start);
bool				finish_meal(t_philo *philo);
bool				check_table_locked(t_mem *mem, unsigned long now);
void				monitor_simulation(t_mem *mem);
unsigned long		get_time(t_mem *mem);
unsigned long		elapsed_since(unsigned long now, unsigned long start);
void				init_time(t_mem *mem);
bool				take_time_doing(t_mem *mem, unsigned long start,
						unsigned long duration);

#endif
