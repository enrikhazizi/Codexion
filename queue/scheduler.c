/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scheduler.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ehazizi <enrik.hazizi@learner.42.tech>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/31 23:23:11 by ehazizi           #+#    #+#             */
/*   Updated: 2026/08/01 21:55:44 by ehazizi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static bool can_take(t_thread *tid, t_dongle *d)
{
	return ((d->thread_id == -1) && (d->thread_queue.heap[0].tid == tid->thread_id));
}

void request_edf(t_thread *tid, t_dongle *d)
{
	t_node new_node;
	int deadline;
	
	pthread_mutex_lock(&d->lock);
	deadline = tid->compile_start + tid->arg->burnout;
	new_node = (t_node){tid->thread_id, deadline};
	insert(&d->thread_queue, new_node);
	while(!can_take(tid, d))
		pthread_cond_wait(&d->cond, &d->lock);
	d->thread_id = tid->thread_id;
	pop(&d->thread_queue);
	pthread_mutex_unlock(&d->lock);
	print_log(tid,"has taken a dongle");
}

void release_dongles(t_dongle *d, t_thread *tid)
{
	pthread_mutex_lock(&d->lock);
	d->thread_id = -1;
	pthread_cond_broadcast(&d->cond); 
	d->available_at = measure_time(&tid->table->program_start) + tid->arg->dongle_cooldown;
	pthread_mutex_unlock(&d->lock);
}

// work in progress
void request_fifo(t_thread *tid, t_dongle *d)
{
	t_node new_node;
	int deadline;
	
	pthread_mutex_lock(&d->lock);
	new_node = (t_node){tid->thread_id, };
	insert(&d->thread_queue, new_node);
	while(!can_take(tid, d))
		pthread_cond_wait(&d->cond, &d->lock);
	d->thread_id = tid->thread_id;
	pop(&d->thread_queue);
	pthread_mutex_unlock(&d->lock);
	print_log(tid,"has taken a dongle");
}