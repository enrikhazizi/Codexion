/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   processes.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ehazizi <enrik.hazizi@learner.42.tech>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/26 23:50:31 by ehazizi           #+#    #+#             */
/*   Updated: 2026/07/29 21:45:17 by ehazizi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	compile(t_thread *tid)
{

	// lock the cooldown
	tid->state = "compile";
    if (tid->thread_id == tid->arg->n_coders - 1)
    {
        pthread_mutex_lock(tid->dongle_right);
        print_log(tid, "has taken a dongle");
        pthread_mutex_lock(tid->dongle_left);
        print_log(tid, "has taken a dongle");
    }
    else
    {
        pthread_mutex_lock(tid->dongle_left);
        print_log(tid, "has taken a dongle");
        pthread_mutex_lock(tid->dongle_right);
        print_log(tid, "has taken a dongle");
    }

	pthread_mutex_lock(&tid->active_lock);
    clock_gettime(CLOCK_MONOTONIC, &tid->start);
    pthread_mutex_unlock(&tid->active_lock);
	usleep(tid->arg->compile);

	// Logging
	print_log(tid, "is compiling");

	
	usleep(tid->arg->dongle_cooldown);
	pthread_mutex_unlock(tid->dongle_left);
	pthread_mutex_unlock(tid->dongle_right);
	return ;
}

void	debugging(t_thread *tid)
{
	tid->state = "debuging";
	usleep(tid->arg->debug);
	print_log(tid, "is debugging");
	return ;
}

void	refactoring(t_thread *tid)
{
	tid->state = "refactoring";
	usleep(tid->arg->refactor);
	print_log(tid, "is refactoring");
	return ;
}

void	*main_function(void *data)
{
	t_thread	*tid;

	tid = (t_thread *)data;
	
	while (!tid->is_finished)
	{
		compile(tid);
		tid->completed_compiles++;
		debugging(tid);
		refactoring(tid);
	}
	pthread_mutex_lock(tid->logging);
	printf("Thread %d done, Compilation done %d\n",
		tid->thread_id, tid->completed_compiles);
	pthread_mutex_unlock(tid->logging);
	pthread_exit(NULL);
}

void	*check_threads(void *data)
{
	t_thread	*tid;
	int			i;
	int			all_done;
	int			elapsed;
	
	tid = (t_thread *)data;
	while (1)
	{
	    i = 0;
	    all_done = 1;
	    while (i < tid[0].arg->n_coders)
	    {
	        if (tid[i].completed_compiles < tid[0].arg->compiles_required)
	            all_done = 0;
			pthread_mutex_lock(&tid[i].active_lock);
			elapsed = measure_time(&tid[i].start);
			pthread_mutex_unlock(&tid[i].active_lock);			
	        if (elapsed >= tid[i].arg->burnout)
	        {
	            tid[i].is_dead = 1;
	            i = -1;
	            break ;
	        }
	        i++;
	    }
	    if (i == -1)
	        break ;
	    if (all_done)
	        break ;
	}
	i = 0;
	while (i < tid[0].arg->n_coders)
	{
		pthread_mutex_lock(&tid[i].active_lock);
    	tid[i].is_finished = 1;
		pthread_mutex_unlock(&tid[i].active_lock);
		i++;
	}
	pthread_exit(NULL);
}