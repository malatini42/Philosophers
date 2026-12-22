/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_faults.c                                      :+:      :+:    :+:   */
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

int	test_init(pthread_mutex_t *mutex, const pthread_mutexattr_t *attr)
{
	int	result;

	if (faults()->budget-- == 0)
		return (1);
	result = pthread_mutex_init(mutex, attr);
	if (result == 0)
		faults()->mutexes++;
	return (result);
}

int	test_destroy(pthread_mutex_t *mutex)
{
	int	result;

	result = pthread_mutex_destroy(mutex);
	assert(result == 0);
	faults()->mutexes--;
	return (result);
}

int	test_create(pthread_t *thread, const pthread_attr_t *attr,
		void *(*start)(void *), void *arg)
{
	int	result;

	if (faults()->budget-- == 0)
		return (1);
	result = pthread_create(thread, attr, start, arg);
	if (result == 0)
		faults()->threads++;
	return (result);
}

int	test_join(pthread_t thread, void **result)
{
	int	status;

	status = pthread_join(thread, result);
	assert(status == 0);
	faults()->threads--;
	return (status);
}
