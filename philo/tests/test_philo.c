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
#include <limits.h>

static int	check_value(char *text, long expected, int valid)
{
	if (!valid)
		expected = 0;
	return (ft_atoi(text) != expected);
}

static int	boundary_tests(void)
{
	char	text[64];
	int		failures;

	snprintf(text, sizeof(text), "%ld", LONG_MIN);
	failures = check_value(text, LONG_MIN, 1);
	snprintf(text, sizeof(text), "%ld", -LONG_MAX);
	failures += check_value(text, -LONG_MAX, 1);
	snprintf(text, sizeof(text), "%ld", LONG_MAX);
	failures += check_value(text, LONG_MAX, 1);
	snprintf(text, sizeof(text), "%lu", (unsigned long)LONG_MAX + 1);
	failures += check_value(text, 0, 0);
	snprintf(text, sizeof(text), "-%lu", (unsigned long)LONG_MAX + 2);
	failures += check_value(text, 0, 0);
	failures += check_value("0x10", 0, 0);
	failures += check_value("0000000-1", 0, 0);
	failures += check_value("000000000000000000000000001", 1, 1);
	return (failures);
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

	failures = parser_tests() + boundary_tests();
	if (failures)
		printf("parser: %d failure(s)\n", failures);
	else
		printf("parser: 28 cases passed\n");
	return (failures != 0);
}
