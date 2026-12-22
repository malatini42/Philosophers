/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_fault_main.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: Codex <codex@openai.com>                    #+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 08:47:08 by Codex             #+#    #+#             */
/*   Updated: 2026/12/22 08:47:08 by Codex            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <philosophers.h>
#include <assert.h>
#include "test_faults.h"

t_faults	*faults(void)
{
	static t_faults	counts;

	return (&counts);
}

int	main(void)
{
	t_mem	mem;
	int		i;

	mem = (t_mem){0};
	mem.number_of_philosophers = 5;
	i = 0;
	while (i <= mem.number_of_philosophers)
	{
		faults()->budget = i++;
		assert(init_simulation(&mem) == -1);
		assert(faults()->mutexes == 0);
	}
	faults()->budget = 6;
	assert(init_simulation(&mem) == 0);
	i = 0;
	while (i < mem.number_of_philosophers)
	{
		faults()->budget = i++;
		assert(manage_threads(&mem) == EXIT_FAILURE);
		assert(faults()->threads == 0 && mem.stop);
	}
	destroy_forks(&mem, 5);
	test_destroy(&mem.state_protect);
	assert(faults()->mutexes == 0);
	return (0);
}
