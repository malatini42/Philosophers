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
	{
		fprintf(stderr, "Usage: philo count die eat sleep [meals]\n");
		return (0);
	}
	mem->meal_limit = 0;
	mem->stop = false;
	if (!save_args(argc, argv, mem))
	{
		fprintf(stderr, "Error: invalid arguments.\n");
		return (0);
	}
	return (check_args(mem) != -1);
}

static void	init_philos(t_mem *mem)
{
	t_philo	*philo;
	int		i;

	i = 0;
	while (i < mem->number_of_philosophers)
	{
		philo = &mem->tab_philos[i];
		philo->id = i;
		philo->last_time_eat = 0;
		philo->meals_eaten = 0;
		philo->mem = mem;
		philo->first_fork = &mem->forks_mutex[i];
		if (i + 1 < mem->number_of_philosophers)
			philo->second_fork = &mem->forks_mutex[i + 1];
		else
		{
			philo->first_fork = &mem->forks_mutex[0];
			philo->second_fork = &mem->forks_mutex[i];
		}
		i++;
	}
}

int	init_simulation(t_mem *mem)
{
	int	i;

	if (pthread_mutex_init(&mem->state_protect, NULL) != 0)
		return (-1);
	i = 0;
	while (i < mem->number_of_philosophers)
	{
		if (pthread_mutex_init(&mem->forks_mutex[i], NULL) != 0)
		{
			destroy_forks(mem, i);
			pthread_mutex_destroy(&mem->state_protect);
			return (-1);
		}
		i++;
	}
	init_philos(mem);
	return (0);
}
