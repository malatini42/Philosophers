/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahautlatinis <mahautlatinis@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/07/19 14:32:21 by malatini          #+#    #+#             */
/*   Updated: 2023/10/13 18:51:30 by mahautlatin      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <philosophers.h>

bool	print_status(t_philo *philo, char *message)
{
	t_mem			*mem;
	unsigned long	now;
	bool			ready;

	mem = philo->mem;
	pthread_mutex_lock(&mem->state_protect);
	now = get_time(mem);
	ready = check_table_locked(mem, now);
	if (ready)
		printf("%lums %d %s\n", now, philo->id + 1, message);
	pthread_mutex_unlock(&mem->state_protect);
	return (ready);
}
