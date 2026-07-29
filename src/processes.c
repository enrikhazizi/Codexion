/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   processes.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ehazizi <enrik.hazizi@learner.42.tech>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/26 23:50:31 by ehazizi           #+#    #+#             */
/*   Updated: 2026/07/28 17:43:58 by ehazizi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	compile(t_thread *tid)
{

	// lock the cooldown
	
	pthread_mutex_lock(tid->dongle_left);
	
	print_log(tid, "has taken a dongle");
	
	pthread_mutex_lock(tid->dongle_right);
	print_log(tid, "has taken a dongle");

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

	usleep(tid->arg->debug);
	print_log(tid, "is debugging");
	return ;
}

void	refactoring(t_thread *tid)
{

	usleep(tid->arg->refactor);
	print_log(tid, "is refactoring");
	return ;
}

void	*main_function(void *data)
{
	t_thread	*tid;
	t_time		time;

	tid = (t_thread *)data;
	clock_gettime(CLOCK_MONOTONIC, &time.start);
	while (tid->completed_compiles != tid->arg->compiles_required)
	{
		clock_gettime(CLOCK_MONOTONIC, &time.end);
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

	tid = (t_thread *)data;
	pthread_exit(NULL);
}