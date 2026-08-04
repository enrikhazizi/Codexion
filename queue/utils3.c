/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils3.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ehazizi <enrik.hazizi@learner.42.tech>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/05 00:12:42 by ehazizi           #+#    #+#             */
/*   Updated: 2026/08/05 00:12:42 by ehazizi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	acquire_dongle(t_thread *tid, t_dongle *d)
{
	struct timespec	ts;

	pthread_mutex_lock(&d->lock);
	while (!can_take(tid, d))
	{
		if (is_finished(tid))
		{
			delete_value(&d->thread_queue, (t_node){tid->thread_id, 0, 0});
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

void	request_dongle(t_thread *tid, t_dongle *d)
{
	t_node	node;

	node = create_node(tid);
	enqueue_dongle(tid, d, node);
	acquire_dongle(tid, d);
}

void	take_dongles(t_thread *tid)
{
	t_dongle	*first;
	t_dongle	*second;
	t_node		node;

	get_dongle_order(tid, &first, &second);
	node = create_node(tid);
	enqueue_dongle(tid, first, node);
	enqueue_dongle(tid, second, node);
	acquire_dongle(tid, first);
	if (is_finished(tid))
	{
		pthread_mutex_lock(&second->lock);
		delete_value(&second->thread_queue, node);
		pthread_mutex_unlock(&second->lock);
		return ;
	}
	acquire_dongle(tid, second);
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
