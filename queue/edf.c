/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   edf.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ehazizi <enrik.hazizi@learner.42.tech>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/31 23:23:11 by ehazizi           #+#    #+#             */
/*   Updated: 2026/08/01 19:36:18 by ehazizi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

// void edf(t_thread *tid)
// {
    
// }
void request_edf(t_thread *tid)
{
    int burnout;
    t_heap *heap_l;
    t_heap *heap_r;
    t_node node_l;
    t_node node_r;
    
    pthread_mutex_lock(tid->active_lock);
    heap_l = &tid->dongle_left->thread_queue;
    heap_r = &tid->dongle_right->thread_queue;
    burnout = tid->arg->burnout;
    node_l = { tid->thread_id, tid->compile_start + burnout};
    tid->dongle_right->thread_id = tid->thread_id;
    tid->dongle_left->timer = ;
    tid->dongle_right->timer = tid->compile_start + burnout;

    
    insert(heap_l, );
    pthread_mutex_unlock(tid->active_lock);
}

void grant_dongle(t_thread *tid)
{
    
} 