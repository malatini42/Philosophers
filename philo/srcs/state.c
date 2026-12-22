/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   state.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahautlatinis <mahautlatinis@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 00:00:00 by malatini          #+#    #+#             */
/*   Updated: 2026/12/15 00:00:00 by malatini         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <philosophers.h>

bool	is_running(t_mem *mem)
{
	bool	running;

	pthread_mutex_lock(&mem->state_protect);
	running = !mem->stop;
	pthread_mutex_unlock(&mem->state_protect);
	return (running);
}

bool	start_meal(t_philo *philo, unsigned long *start)
{
	t_mem	*mem;
	bool	alive;

	mem = philo->mem;
	pthread_mutex_lock(&mem->state_protect);
	*start = get_time(mem);
	alive = check_table_locked(mem, *start);
	if (alive)
	{
		philo->last_time_eat = *start;
		printf("%lums %d is eating\n", *start, philo->id + 1);
	}
	pthread_mutex_unlock(&mem->state_protect);
	return (alive);
}

bool	finish_meal(t_philo *philo)
{
	t_mem	*mem;
	bool	continue_eating;

	mem = philo->mem;
	pthread_mutex_lock(&mem->state_protect);
	continue_eating = check_table_locked(mem, get_time(mem));
	if (continue_eating && mem->meal_limit != 0)
	{
		philo->meals_eaten++;
		continue_eating = (philo->meals_eaten < mem->meal_limit);
	}
	pthread_mutex_unlock(&mem->state_protect);
	return (continue_eating);
}
