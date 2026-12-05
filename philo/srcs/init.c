/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahautlatinis <mahautlatinis@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/07/20 09:22:14 by malatini          #+#    #+#             */
/*   Updated: 2023/10/13 18:51:05 by mahautlatin      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <philosophers.h>

int	init_args(int argc, char **argv, t_mem *mem)
{
	if (argc < 5 || argc > 6)
		return (0);
	init_mem(mem);
	if (save_args(argc, argv, mem) == 0)
	{
		fprintf(stderr, "Error: invalid arguments.\n");
		return (0);
	}
	if (check_args(mem) == -1)
		return (0);
	if (mem->number_of_philosophers == 1)
	{
		manage_only_one_philo(mem);
		return (2);
	}
	return (1);
}

int	init_philos(t_mem *mem)
{
	int	i;

	i = 0;
	while (i < mem->number_of_philosophers)
	{
		mem->tab_philos[i].id = i;
		mem->tab_philos[i].last_time_eat = 0;
		mem->tab_philos[i].counter_eat = 0;
		mem->tab_philos[i].mem = (void *)mem;
		i++;
	}
	return (SUCCESS);
}

void	init_mem(t_mem *mem)
{
	mem->number_of_philosophers = 0;
	mem->time_to_die = 0;
	mem->t_to_eat = 0;
	mem->option_specified = false;
	mem->number_of_times_each_philosopher_must_eat = 0;
	mem->stop = false;
	init_time(mem);
	mem->stop = false;
	return ;
}

static int	init_philo_mutexes(t_mem *mem, int index)
{
	int	result;

	result = pthread_mutex_init(&mem->forks_mutex[index], NULL);
	if (result != 0)
		return (result);
	result = pthread_mutex_init(&mem->eating_mutex[index], NULL);
	if (result != 0)
	{
		pthread_mutex_destroy(&mem->forks_mutex[index]);
		return (result);
	}
	mem->tab_philos[index].fork_r = &mem->forks_mutex[index];
	mem->tab_philos[index].eating = &mem->eating_mutex[index];
	return (0);
}

int	init_all_mutex(t_mem *mem)
{
	int				i;
	int				result;

	i = 0;
	while (i < mem->number_of_philosophers)
	{
		result = init_philo_mutexes(mem, i);
		if (result != 0)
			break ;
		if (i != mem->number_of_philosophers - 1)
			mem->tab_philos[i].fork_l = &mem->forks_mutex[i + 1];
		else
			mem->tab_philos[i].fork_l = &mem->forks_mutex[0];
		i++;
	}
	if (result != 0)
	{
		destroy_philo_mutexes(mem, i);
		return (result);
	}
	return (0);
}
