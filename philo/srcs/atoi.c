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

/* Accumulate negative values so LONG_MIN never needs a positive mirror. */
long	ft_atoi(char *str)
{
	int		index;
	int		sign;
	int		digit;
	long	value;
	long	limit;

	if (!parse_sign(str, &index, &sign))
		return (0);
	limit = -LONG_MAX;
	if (sign < 0)
		limit = LONG_MIN;
	value = 0;
	while (str[index])
	{
		if (!ft_isdigit(str[index]))
			return (0);
		digit = str[index++] - '0';
		if (value < (limit + digit) / 10)
			return (0);
		value = value * 10 - digit;
	}
	if (sign < 0)
		return (value);
	return (-value);
}
