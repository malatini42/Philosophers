/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_args.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahautlatinis <mahautlatinis@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/06/29 18:22:27 by malatini          #+#    #+#             */
/*   Updated: 2023/10/13 18:51:01 by mahautlatin      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <philosophers.h>
#include <limits.h>

static int	assign_argument(t_mem *mem, int index, char **argv)
{
	long	value;

	value = ft_atoi(argv[index]);
	if (value < 1 || value > INT_MAX)
		return (0);
	if (index == 1)
		mem->number_of_philosophers = value;
	else if (index == 2)
		mem->time_to_die = value;
	else if (index == 3)
		mem->t_to_eat = value;
	else if (index == 4)
		mem->time_to_sleep = value;
	else
	{
		mem->number_of_times_each_philosopher_must_eat = value;
		mem->option_specified = true;
	}
	return (1);
}

int	save_args(int argc, char **argv, t_mem *mem)
{
	int	index;

	index = 1;
	while (index < argc)
	{
		if (!assign_argument(mem, index, argv))
			return (0);
		index++;
	}
	return (1);
}

int	check_args(t_mem *mem)
{
	if (mem->number_of_philosophers > 200)
	{
		printf("Error.\nTesting with too many philosophers is dangerous.\n");
		return (-1);
	}
	if (mem->number_of_philosophers < 1 || mem->time_to_die < 1
		|| mem->t_to_eat < 1 || mem->time_to_sleep < 1
		|| (mem->number_of_times_each_philosopher_must_eat < 1
			&& mem->option_specified == true))
	{
		printf("Error.\nWrong values.\n");
		return (-1);
	}
	return (1);
}
