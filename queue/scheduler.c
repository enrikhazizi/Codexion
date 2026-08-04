/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scheduler.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ehazizi <enrik.hazizi@learner.42.tech>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/31 23:23:11 by ehazizi           #+#    #+#             */
/*   Updated: 2026/08/04 21:49:27 by ehazizi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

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

void	lock_pair(t_dongle *a, t_dongle *b)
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

int	try_grab(t_thread *tid, t_dongle *a, t_dongle *b)
{
	if (!can_take_both(tid, a, b))
		return (0);
	a->thread_id = tid->thread_id;
	b->thread_id = tid->thread_id;
	pop(&a->thread_queue);
	pop(&b->thread_queue);
	return (1);
}

void	request_both_dongles(t_thread *tid, t_dongle *a, t_dongle *b)
{
	t_node	n;
	int		granted;

	n = create_node(tid);
	set_queue_state(a, b, n, 1);
	granted = wait_until_granted(tid, a, b);
	if (granted)
	{
		print_log(tid, "has taken a dongle");
		print_log(tid, "has taken a dongle");
	}
	else
		set_queue_state(a, b, n, 0);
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
