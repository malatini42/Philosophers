/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahautlatinis <mahautlatinis@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/10/13 18:37:17 by mahautlatin       #+#    #+#             */
/*   Updated: 2023/10/13 18:54:47 by mahautlatin      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <philosophers.h>

int	main(int argc, char **argv)
{
	t_mem	mem;
	int		result;

	if (setvbuf(stdout, NULL, _IOLBF, 0) != 0
		|| !init_args(argc, argv, &mem))
		return (EXIT_FAILURE);
	if (mem.number_of_philosophers == 1)
	{
		manage_only_one_philo(&mem);
		return (EXIT_SUCCESS);
	}
	if (init_simulation(&mem) != 0)
	{
		fprintf(stderr, "Error: could not initialize simulation.\n");
		return (EXIT_FAILURE);
	}
	result = manage_threads(&mem);
	destroy_forks(&mem, mem.number_of_philosophers);
	pthread_mutex_destroy(&mem.state_protect);
	return (result);
}
