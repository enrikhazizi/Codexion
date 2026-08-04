/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scheduler.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ehazizi <enrik.hazizi@learner.42.tech>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/31 23:23:11 by ehazizi           #+#    #+#             */
/*   Updated: 2026/08/03 19:09:10 by ehazizi          ###   ########.fr       */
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

bool	can_take_both(t_thread *tid, t_dongle *a, t_dongle *b)
{
	int	cooldown;

	if (a->thread_queue.size == 0 || b->thread_queue.size == 0)
		return (false);
	cooldown = measure_time(&tid->table->program_start);
	return (a->thread_id == -1 && b->thread_id == -1
		&& a->thread_queue.heap[0].tid == tid->thread_id
		&& b->thread_queue.heap[0].tid == tid->thread_id
		&& cooldown >= a->available_at
		&& cooldown >= b->available_at);
}

static void	lock_pair(t_dongle *a, t_dongle *b)
{
	if (a < b)
	{
		pthread_mutex_lock(&a->lock);
		pthread_mutex_lock(&b->lock);
	}
	else
	{
		pthread_mutex_lock(&b->lock);
		pthread_mutex_lock(&a->lock);
	}
}

static int	try_grab(t_thread *tid, t_dongle *a, t_dongle *b)
{
	t_node	na;
	t_node	nb;

	na = create_node(tid);
	nb = create_node(tid);
	insert(&a->thread_queue, na);
	insert(&b->thread_queue, nb);
	if (!can_take_both(tid, a, b))
	{
		delete_value(&a->thread_queue, na);
		delete_value(&b->thread_queue, nb);
		return (0);
	}
	a->thread_id = tid->thread_id;
	b->thread_id = tid->thread_id;
	pop(&a->thread_queue);
	pop(&b->thread_queue);
	return (1);
}

void	request_both_dongles(t_thread *tid, t_dongle *a, t_dongle *b)
{
	struct timespec	ts;

	while (!is_finished(tid))
	{
		lock_pair(a, b);
		if (try_grab(tid, a, b))
		{
			pthread_mutex_unlock(&a->lock);
			pthread_mutex_unlock(&b->lock);
			print_log(tid, "has taken a dongle");
			print_log(tid, "has taken a dongle");
			return ;
		}
		pthread_mutex_unlock(&a->lock);
		pthread_mutex_unlock(&b->lock);
		make_deadline(&ts, 1);
		pthread_mutex_lock(&a->lock);
		pthread_cond_timedwait(&a->cond, &a->lock, &ts);
		pthread_mutex_unlock(&a->lock);
	}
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

void	release_dongles(t_dongle *d, t_thread *tid)
{
	pthread_mutex_lock(&d->lock);
	d->thread_id = -1;
	pthread_cond_broadcast(&d->cond);
	d->available_at = (measure_time(&tid->table->program_start)
			+ tid->arg->dongle_cooldown);
	pthread_mutex_unlock(&d->lock);
}
