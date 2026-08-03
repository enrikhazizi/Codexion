/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scheduler.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ehazizi <enrik.hazizi@learner.42.tech>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/31 23:23:11 by ehazizi           #+#    #+#             */
/*   Updated: 2026/08/03 18:55:23 by ehazizi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static bool	can_take(t_thread *tid, t_dongle *d)
{
	int	cooldown;

	cooldown = measure_time(&tid->table->program_start);
	return ((d->thread_id == -1)
		&& (d->thread_queue.heap[0].tid == tid->thread_id)
		&& cooldown >= d->available_at);
}

static void	make_deadline(struct timespec *ts, int ms_from_now)
{
	long	total_nsec;

	clock_gettime(CLOCK_REALTIME, ts);
	total_nsec = ts->tv_nsec + (long)ms_from_now * 1000000L;
	ts->tv_sec += total_nsec / 1000000000L;
	ts->tv_nsec = total_nsec % 1000000000L;
}

static t_node	create_node(t_thread *tid)
{
	t_node		node;
	static int	counter;

	pthread_mutex_lock(&tid->table->active_lock);
	if (strcmp(tid->arg->scheduler, "edf") == 0)
		node = (t_node){tid->thread_id, tid->compile_start + tid->arg->burnout};
	else
	{
		counter++;
		node = (t_node){tid->thread_id, counter};
	}
	pthread_mutex_unlock(&tid->table->active_lock);
	return (node);
}

void	request_dongle(t_thread *tid, t_dongle *d)
{
	t_node			new_node;
	struct timespec	ts;

	pthread_mutex_lock(&d->lock);
	new_node = create_node(tid);
	insert(&d->thread_queue, new_node);
	while (!can_take(tid, d))
	{
		if (is_finished(tid))
		{
			delete_value(&d->thread_queue, new_node);
			pthread_mutex_unlock(&d->lock);
			return ;
		}
		make_deadline(&ts, 1);
		pthread_cond_timedwait(&d->cond, &d->lock, &ts);
	}
	d->thread_id = tid->thread_id;
	pop(&d->thread_queue);
	pthread_mutex_unlock(&d->lock);
	print_log(tid, "has taken a dongle");
}

t_node	create_node(t_thread *tid)
{
	int				deadline;
	static int		counter;
	t_node			new_node;

	pthread_mutex_lock(&tid->table->active_lock);
	if (strcmp(tid->arg->scheduler, "edf") == 0)
	{
		deadline = tid->compile_start + tid->arg->burnout;
		new_node = ((t_node){tid->thread_id, deadline});
	}
	else
	{
		counter++;
		new_node = ((t_node){tid->thread_id, counter});
	}
	pthread_mutex_unlock(&tid->table->active_lock);
	return (new_node);
}

void	release_dongles(t_dongle *d, t_thread *tid)
{
	pthread_mutex_lock(&d->lock);
	d->thread_id = -1;
	pthread_cond_broadcast(&d->cond);
	d->available_at = (measure_time(&tid->table->program_start)
			+ tid->arg->dongle_cooldown);
	pthread_mutex_unlock(&d->lock);
}
