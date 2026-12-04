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
	t_mem			mem;
	int				result;
	pthread_mutex_t	m_stop;
	pthread_mutex_t	m_write;

	if (pthread_mutex_init(&m_stop, NULL))
		return (errno);
	mem.stop_protect = m_stop;
	if (pthread_mutex_init(&m_write, NULL))
		return (errno);
	mem.write_protect = m_write;
	result = init_args(argc, argv, &mem);
	if (result == 2)
		return (EXIT_SUCCESS);
	if (result == 0)
		return (EXIT_FAILURE);
	if (init_all_mutex(&mem) != 0)
		return (errno);
	init_philos(&mem);
	return (manage_threads(&mem));
}
