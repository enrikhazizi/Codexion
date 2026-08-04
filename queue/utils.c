/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ehazizi <enrik.hazizi@learner.42.tech>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/03 18:36:06 by ehazizi           #+#    #+#             */
/*   Updated: 2026/08/03 18:38:03 by ehazizi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	swap(t_node *a, t_node *b)
{
	t_node	temp;

	temp = *a;
	*a = *b;
	*b = temp;
}

void	init_heap(t_heap *queue, int size)
{
	queue->size = 0;
	queue->heap = malloc(sizeof(t_node) * size);
	if (!queue->heap)
		return ;
}

int	measure_time(struct timespec *time)
{
	struct timespec	now;

	clock_gettime(CLOCK_MONOTONIC, &now);
	return ((now.tv_sec - time->tv_sec) * 1000
		+ (now.tv_nsec - time->tv_nsec) / 1000000);
}

void	make_deadline(struct timespec *ts, int ms_from_now)
{
	long	total_nsec;

	clock_gettime(CLOCK_REALTIME, ts);
	total_nsec = ts->tv_nsec + (long)ms_from_now * 1000000L;
	ts->tv_sec += total_nsec / 1000000000L;
	ts->tv_nsec = total_nsec % 1000000000L;
}

void	print_log(t_thread *tid, char *msg)
{
	int	time;

	pthread_mutex_lock(&tid->table->log_lock);
	time = measure_time(&tid->table->program_start);
	if (tid->is_dead)
	{
		pthread_mutex_unlock(&tid->table->log_lock);
		return ;
	}
	printf("%d %d %s\n", time, tid->thread_id, msg);
	pthread_mutex_unlock(&tid->table->log_lock);
}
