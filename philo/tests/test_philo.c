/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_philo.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahautlatinis <mahautlatinis@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/10/13 18:37:17 by mahautlatin       #+#    #+#             */
/*   Updated: 2023/10/13 18:54:47 by mahautlatin      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <philosophers.h>

static int	check_value(char *text, long expected, int valid)
{
	long	actual;

	actual = ft_atoi(text);
	if (valid && actual != expected)
		return (1);
	if (!valid && actual == 0 && text[0] != '0')
		return (0);
	if (!valid)
		return (1);
	return (0);
}

static int	parser_tests(void)
{
	int	failures;

	failures = 0;
	failures += check_value("0", 0, 1);
	failures += check_value("1", 1, 1);
	failures += check_value("42", 42, 1);
	failures += check_value("999", 999, 1);
	failures += check_value("+1", 1, 1);
	failures += check_value("-1", -1, 1);
	failures += check_value("+42", 42, 1);
	failures += check_value("-42", -42, 1);
	failures += check_value("0007", 7, 1);
	failures += check_value("2147483647", 2147483647, 1);
	failures += check_value("", 0, 0);
	failures += check_value("+", 0, 0);
	failures += check_value("-", 0, 0);
	failures += check_value("++1", 0, 0);
	failures += check_value("--1", 0, 0);
	failures += check_value("+-1", 0, 0);
	failures += check_value("1x", 0, 0);
	failures += check_value("x1", 0, 0);
	failures += check_value(" 1", 0, 0);
	failures += check_value("1 ", 0, 0);
	return (failures);
}

int	main(void)
{
	int	failures;

	failures = parser_tests();
	if (failures)
		printf("parser: %d failure(s)\n", failures);
	else
		printf("parser: 20 cases passed\n");
	return (failures != 0);
}
