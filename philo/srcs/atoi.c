/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   atoi.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahautlatinis <mahautlatinis@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/06/29 17:54:50 by malatini          #+#    #+#             */
/*   Updated: 2023/10/13 18:50:24 by mahautlatin      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include <philosophers.h>
#include <limits.h>

int	ft_isdigit(int c)
{
	if (c >= '0' && c <= '9')
		return (1);
	return (0);
}

static int	parse_sign(char *str, int *index, int *sign)
{
	*index = 0;
	*sign = 1;
	if (str[*index] == '+' || str[*index] == '-')
	{
		if (str[*index] == '-')
			*sign = -1;
		(*index)++;
	}
	return (str[*index] != '\0');
}

static int	parse_digits(char *str, int *index, long *value)
{
	*value = 0;
	while (str[*index])
	{
		if (!ft_isdigit(str[*index])
			|| *value > (LONG_MAX - (str[*index] - '0')) / 10)
			return (0);
		*value = *value * 10 + (str[*index] - '0');
		(*index)++;
	}
	return (1);
}

long	ft_atoi(char *str)
{
	int		index;
	int		sign;
	long	value;

	if (!parse_sign(str, &index, &sign)
		|| !parse_digits(str, &index, &value))
		return (0);
	if (sign < 0 && value == LONG_MAX)
		return (LONG_MIN);
	return (value * sign);
}
