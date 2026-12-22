/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_state.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: Codex <codex@openai.com>                    #+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 08:47:08 by Codex             #+#    #+#             */
/*   Updated: 2026/12/22 08:47:08 by Codex            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <philosophers.h>
#include <assert.h>

static void	check_deadline(t_mem *mem)
{
	t_philo	*first;
	t_philo	*second;

	first = &mem->tab_philos[0];
	second = &mem->tab_philos[1];
	first->last_time_eat = 80;
	second->last_time_eat = 0;
	assert(check_table_locked(mem, 99));
	assert(!check_table_locked(mem, 100));
	assert(mem->stop);
	assert(!check_table_locked(mem, 101));
	assert(!check_table_locked(mem, 200));
}

static void	check_quota(t_mem *mem)
{
	mem->stop = false;
	mem->meal_limit = 2;
	mem->tab_philos[1].meals_eaten = 2;
	assert(check_table_locked(mem, 100));
	assert(check_table_locked(mem, 179));
	mem->tab_philos[0].meals_eaten = 2;
	assert(!check_table_locked(mem, 180));
	assert(mem->stop);
}

static void	check_forks(t_mem *mem)
{
	int		i;
	t_philo	*p;

	i = 0;
	while (i < mem->number_of_philosophers)
	{
		p = &mem->tab_philos[i++];
		assert(p->first_fork < p->second_fork);
		if (i < MAX_PHILOS)
		{
			assert(p->first_fork == &mem->forks_mutex[i - 1]);
			assert(p->second_fork == &mem->forks_mutex[i]);
		}
		else
		{
			assert(p->first_fork == &mem->forks_mutex[0]);
			assert(p->second_fork == &mem->forks_mutex[i - 1]);
		}
	}
}

int	main(void)
{
	t_mem	mem;

	mem = (t_mem){0};
	mem.number_of_philosophers = MAX_PHILOS;
	mem.time_to_die = 100;
	assert(init_simulation(&mem) == 0);
	check_forks(&mem);
	mem.number_of_philosophers = 2;
	pthread_mutex_lock(&mem.state_protect);
	check_deadline(&mem);
	check_quota(&mem);
	pthread_mutex_unlock(&mem.state_protect);
	assert(elapsed_since(9, 10) == 0);
	assert(elapsed_since(10, 10) == 0);
	assert(elapsed_since(11, 10) == 1);
	destroy_forks(&mem, MAX_PHILOS);
	pthread_mutex_destroy(&mem.state_protect);
	return (0);
}
