/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ehazizi <enrik.hazizi@learner.42.tech>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/03 18:36:33 by ehazizi           #+#    #+#             */
/*   Updated: 2026/08/04 21:43:01 by ehazizi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	measure_time(struct timespec *time)
{
	struct timespec	now;

	clock_gettime(CLOCK_MONOTONIC, &now);
	return ((now.tv_sec - time->tv_sec) * 1000
		+ (now.tv_nsec - time->tv_nsec) / 1000000);
}

void	cleanup(t_thread *data, t_table *table)
{
	int	i;

	i = 0;
	while (i < data->arg->n_dongles)
	{
		pthread_mutex_destroy(&table->dongles[i].lock);
		pthread_cond_destroy(&table->dongles[i].cond);
		free(table->dongles[i].thread_queue.heap);
		i++;
	}
	pthread_mutex_destroy(&table->active_lock);
	pthread_mutex_destroy(&table->log_lock);
	free(table->coders);
	free(table->dongles);
	free(data);
}

int	is_finished(t_thread *tid)
{
	int	val;

	pthread_mutex_lock(&tid->table->active_lock);
	val = tid->is_finished;
	pthread_mutex_unlock(&tid->table->active_lock);
	return (val);
}

t_node	create_node(t_thread *tid)
{
	t_node		node;
	static int	counter;

	pthread_mutex_lock(&tid->table->active_lock);
	counter++;
	if (strcmp(tid->arg->scheduler, "edf") == 0)
		node = (t_node){tid->thread_id,
			tid->compile_start + tid->arg->burnout, counter};
	else
		node = (t_node){tid->thread_id, counter, counter};   // was -counter
	pthread_mutex_unlock(&tid->table->active_lock);
	return (node);
}

void	make_deadline(struct timespec *ts, int ms_from_now)
{
	long	total_nsec;

	clock_gettime(CLOCK_REALTIME, ts);
	total_nsec = ts->tv_nsec + (long)ms_from_now * 1000000L;
	ts->tv_sec += total_nsec / 1000000000L;
	ts->tv_nsec = total_nsec % 1000000000L;
}
