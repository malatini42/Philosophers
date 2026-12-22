/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   timer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahautlatinis <mahautlatinis@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/06/30 13:44:49 by malatini          #+#    #+#             */
/*   Updated: 2023/10/13 18:52:59 by mahautlatin      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <philosophers.h>

static unsigned long long	read_clock(void)
{
	struct timespec	time;

	clock_gettime(CLOCK_MONOTONIC, &time);
	return ((unsigned long long)time.tv_sec * 1000 + time.tv_nsec / 1000000);
}

unsigned long	elapsed_since(unsigned long now, unsigned long start)
{
	if (now < start)
		return (0);
	return (now - start);
}

bool	take_time_doing(t_mem *mem, unsigned long start, unsigned long duration)
{
	while (elapsed_since(get_time(mem), start) < duration)
	{
		if (mem->number_of_philosophers != 1 && !is_running(mem))
			return (false);
		usleep(500);
	}
	return (true);
}

unsigned long	get_time(t_mem *mem)
{
	unsigned long long	now;

	now = read_clock();
	if (now < mem->time_first)
		return (0);
	return (now - mem->time_first);
}

void	init_time(t_mem *mem)
{
	mem->time_first = read_clock();
}
