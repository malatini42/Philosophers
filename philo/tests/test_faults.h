/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_faults.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: Codex <codex@openai.com>                    #+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 08:47:08 by Codex             #+#    #+#             */
/*   Updated: 2026/12/22 08:47:08 by Codex            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef TEST_FAULTS_H
# define TEST_FAULTS_H

# include <pthread.h>

typedef struct s_faults
{
	int	budget;
	int	mutexes;
	int	threads;
}	t_faults;

t_faults	*faults(void);
int			test_destroy(pthread_mutex_t *mutex);

#endif
