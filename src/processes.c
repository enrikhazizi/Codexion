/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   processes.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ehazizi <enrik.hazizi@learner.42.tech>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/26 23:50:31 by ehazizi           #+#    #+#             */
/*   Updated: 2026/07/30 21:57:26 by ehazizi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	compile(t_thread *tid)
{

	// lock the cooldown
	if (tid->thread_id == tid->arg->n_coders - 1)
	{
		request_edf(tid, tid->queue);
		pthread_mutex_lock(&tid->dongle_right->dongle);
		print_log(tid, "has taken a dongle");
		request_edf(tid, tid->queue);
		pthread_mutex_lock(&tid->dongle_left->dongle);
		print_log(tid, "has taken a dongle");
	}
	else
	{
		request_edf(tid, tid->queue);
		pthread_mutex_lock(&tid->dongle_left->dongle);
		print_log(tid, "has taken a dongle");
		request_edf(tid, tid->queue);
		pthread_mutex_lock(&tid->dongle_right->dongle);
		print_log(tid, "has taken a dongle");
	}
	

	pthread_mutex_lock(tid->active_lock);
	tid->compile_start = measure_time(&tid->program_start);
	pthread_mutex_unlock(tid->active_lock);

	// Logging
	
	print_log(tid, "is compiling");
	usleep(tid->arg->compile);
	
	pthread_mutex_unlock(&tid->dongle_left->dongle);
	pthread_mutex_unlock(&tid->dongle_right->dongle);
	return ;
}

void	debugging(t_thread *tid)
{
	print_log(tid, "is debugging");
	usleep(tid->arg->debug);
	return ;
}

void	refactoring(t_thread *tid)
{
	print_log(tid, "is refactoring");
	usleep(tid->arg->refactor);
	return ;
}

void	*main_function(void *data)
{
	t_thread	*tid;

	tid = (t_thread *)data;
	
	while (!tid->is_finished)
	{
		compile(tid);
		start_cooldown(tid);
		display(tid->queue);
		pthread_mutex_lock(tid->active_lock);
		tid->completed_compiles++;
		pthread_mutex_unlock(tid->active_lock);
		debugging(tid);
		refactoring(tid);
		
	}

	print_log(tid, "finished working");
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
			pthread_mutex_lock(tid[i].active_lock);
			elapsed = measure_time(&tid[i].program_start) - tid[i].compile_start;
			pthread_mutex_unlock(tid[i].active_lock);			
			if (elapsed >= tid[i].arg->burnout)
			{
				pthread_mutex_lock(tid[i].logging);
				tid[i].is_dead = 1;
				printf("%d %d burned out\n", measure_time(&tid[i].program_start), tid[i].thread_id);
				pthread_mutex_unlock(tid[i].logging);
				i = -1;
				break ;
			}
			i++;
		}
		usleep(5000);
		if (i == -1)
			break ;
		if (all_done)
			break ;
	}
	i = 0;
	while (i < tid[0].arg->n_coders)
		tid[i++].is_finished = 1;
	pthread_exit(NULL);
}