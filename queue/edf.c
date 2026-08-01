/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   edf.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ehazizi <enrik.hazizi@learner.42.tech>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/31 23:23:11 by ehazizi           #+#    #+#             */
/*   Updated: 2026/08/01 20:21:36 by ehazizi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

// void edf(t_thread *tid)
// {
	
// }
void request_edf(t_thread *tid)
{
	int		burnout;
	t_heap	*heap_l;
	t_heap	*heap_r;
	t_node	new_node;
	
	pthread_mutex_lock(&tid->table->active_lock);
	heap_l = &tid->dongle_left->thread_queue;
	heap_r = &tid->dongle_right->thread_queue;
	burnout = tid->arg->burnout;
	
	new_node = (t_node){ tid->thread_id, tid->compile_start + burnout};
	insert(heap_l, new_node);
	new_node = (t_node){ tid->thread_id, tid->compile_start + burnout};
	insert(heap_r, new_node);
	
	pthread_mutex_unlock(&tid->table->active_lock);
}

// void grant_dongle(t_thread *tid)
// {
	
// } 