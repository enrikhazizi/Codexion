/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scheduler.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ehazizi <enrik.hazizi@learner.42.tech>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/31 23:23:11 by ehazizi           #+#    #+#             */
/*   Updated: 2026/08/10 19:02:06 by ehazizi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

bool	can_take(t_thread *tid, t_dongle *d)
{
	int	cooldown;

	cooldown = measure_time(&tid->table->program_start);
	return (d->thread_id == -1
		&& d->thread_queue.size > 0
		&& d->thread_queue.heap[0].tid == tid->thread_id
		&& cooldown >= d->available_at);
}


void	get_dongle_order(t_thread *tid, t_dongle **first,
	t_dongle **second)
{
	if (tid->thread_id == 1)
	{
		*first = tid->dongle_left;
		*second = tid->dongle_right;
	}
	else
	{
		*first = tid->dongle_right;
		*second = tid->dongle_left;
	}
}

void	enqueue_dongle(t_thread *tid, t_dongle *d, t_node node)
{
	pthread_mutex_lock(&d->lock);
	insert(&d->thread_queue, node);
	pthread_mutex_unlock(&d->lock);
	(void)tid;
}
