/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosophers.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahautlatinis <mahautlatinis@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/06/29 17:38:37 by malatini          #+#    #+#             */
/*   Updated: 2023/10/13 18:51:12 by mahautlatin      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <philosophers.h>

void	destroy_forks(t_mem *mem, int count)
{
	while (count > 0)
		pthread_mutex_destroy(&mem->forks_mutex[--count]);
}

void	manage_only_one_philo(t_mem *mem)
{
	unsigned long	start;

	init_time(mem);
	start = get_time(mem);
	printf("%lums %d has taken a fork\n", start, 1);
	take_time_doing(mem, start, mem->time_to_die);
	printf("%lums %d is dead\n", get_time(mem), 1);
}

int	manage_threads(t_mem *mem)
{
	int	started;
	int	i;

	started = 0;
	pthread_mutex_lock(&mem->state_protect);
	while (started < mem->number_of_philosophers
		&& pthread_create(&mem->philos_threads[started], NULL, give_actions,
			&mem->tab_philos[started]) == 0)
		started++;
	init_time(mem);
	mem->stop = (started != mem->number_of_philosophers);
	pthread_mutex_unlock(&mem->state_protect);
	if (started == mem->number_of_philosophers)
		monitor_simulation(mem);
	i = 0;
	while (i < started)
		pthread_join(mem->philos_threads[i++], NULL);
	if (started != mem->number_of_philosophers)
	{
		fprintf(stderr, "Error: could not start all philosophers.\n");
		return (EXIT_FAILURE);
	}
	return (EXIT_SUCCESS);
}
