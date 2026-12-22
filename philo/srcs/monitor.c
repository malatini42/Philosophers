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

/* Check every active deadline under the same lock as the next action. */
bool	check_table_locked(t_mem *mem, unsigned long now)
{
	int		i;
	t_philo	*oldest;
	t_philo	*philo;

	if (mem->stop)
		return (false);
	i = 0;
	oldest = NULL;
	while (i < mem->number_of_philosophers)
	{
		philo = &mem->tab_philos[i++];
		if (mem->meal_limit && philo->meals_eaten >= mem->meal_limit)
			continue ;
		if (!oldest || philo->last_time_eat < oldest->last_time_eat)
			oldest = philo;
	}
	if (oldest && elapsed_since(now, oldest->last_time_eat) < mem->time_to_die)
		return (true);
	mem->stop = true;
	if (oldest)
		printf("%lums %d is dead\n", now, oldest->id + 1);
	return (false);
}

void	monitor_simulation(t_mem *mem)
{
	bool	running;

	running = true;
	while (running)
	{
		pthread_mutex_lock(&mem->state_protect);
		running = check_table_locked(mem, get_time(mem));
		pthread_mutex_unlock(&mem->state_protect);
		if (running)
			usleep(500);
	}
}
