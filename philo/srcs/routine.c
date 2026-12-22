/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahautlatinis <mahautlatinis@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/06/29 18:25:59 by malatini          #+#    #+#             */
/*   Updated: 2023/10/13 18:51:33 by mahautlatin      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <philosophers.h>

static bool	eat(t_philo *philo)
{
	t_mem			*mem;
	unsigned long	start;
	bool			keep_going;

	mem = philo->mem;
	pthread_mutex_lock(philo->first_fork);
	if (!print_status(philo, "has taken a fork"))
	{
		pthread_mutex_unlock(philo->first_fork);
		return (false);
	}
	pthread_mutex_lock(philo->second_fork);
	keep_going = (print_status(philo, "has taken a fork")
			&& start_meal(philo, &start)
			&& take_time_doing(mem, start, mem->t_to_eat)
			&& finish_meal(philo));
	pthread_mutex_unlock(philo->second_fork);
	pthread_mutex_unlock(philo->first_fork);
	return (keep_going);
}

void	*give_actions(void *arg)
{
	t_philo	*philo;
	t_mem	*mem;

	philo = arg;
	mem = philo->mem;
	if (!is_running(mem))
		return (NULL);
	if (philo->id % 2 != 0)
		usleep(500);
	while (is_running(mem) && eat(philo))
	{
		if (!print_status(philo, "is sleeping")
			|| !take_time_doing(mem, get_time(mem), mem->time_to_sleep)
			|| !print_status(philo, "is thinking"))
			break ;
	}
	return (NULL);
}
