/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahautlatinis <mahautlatinis@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 00:00:00 by malatini          #+#    #+#             */
/*   Updated: 2026/12/15 00:00:00 by malatini         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <philosophers.h>

static void	check_philosophers(t_mem *mem, unsigned long now)
{
	int		i;
	bool	full;
	t_philo	*philo;

	i = 0;
	full = true;
	while (i < mem->number_of_philosophers)
	{
		philo = &mem->tab_philos[i++];
		if (mem->meal_limit == 0 || philo->meals_eaten < mem->meal_limit)
		{
			full = false;
			if (!is_alive_locked(philo, now))
				return ;
		}
	}
	if (full)
		mem->stop = true;
}

void	monitor_simulation(t_mem *mem)
{
	bool	running;

	running = true;
	while (running)
	{
		pthread_mutex_lock(&mem->state_protect);
		if (!mem->stop)
			check_philosophers(mem, get_time(mem));
		running = !mem->stop;
		pthread_mutex_unlock(&mem->state_protect);
		if (running)
			usleep(500);
	}
}
