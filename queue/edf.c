/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scheduler.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ehazizi <enrik.hazizi@learner.42.tech>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/31 23:23:11 by ehazizi           #+#    #+#             */
/*   Updated: 2026/07/31 23:23:11 by ehazizi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

// void edf(t_thread *tid)
// {
    
// }
void request_edf(t_thread *tid, t_heap *heap)
{
    t_node new_node;
    int burnout;

    pthread_mutex_lock(tid->active_lock);
    burnout = tid->arg->burnout;
    new_node.thread_id = tid->thread_id;
    new_node.time_left = tid->compile_start + burnout;

    insert(heap, new_node);
    pthread_mutex_unlock(tid->active_lock);
}

void grant_dongle(t_thread *tid)
{
    
} 