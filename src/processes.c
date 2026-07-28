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
	struct timespec	now;
	long			elapsed_ms;

	elapsed_ms = 0;
	// lock the cooldown
	pthread_mutex_lock(tid->dongle_left);
	pthread_mutex_lock(tid->dongle_right);
	usleep(tid->arg->compile);
	clock_gettime(CLOCK_MONOTONIC, &now);
	elapsed_ms = (now.tv_sec - tid->start.tv_sec) * 1000 + (now.tv_nsec - tid->start.tv_nsec) / 1000000;
	// Logging
	pthread_mutex_lock(&tid->logging);
	printf("%ld %d is compiling\n", elapsed_ms, tid->thread_id);
	
	pthread_mutex_unlock(&tid->logging);
	pthread_mutex_unlock(tid->dongle_left);
	pthread_mutex_unlock(tid->dongle_right);
	return ;
}

void	debugging(t_thread *tid)
{
	struct timespec	now;
	long			elapsed_ms;

	elapsed_ms = 0;
	usleep(tid->arg->debug);
	clock_gettime(CLOCK_MONOTONIC, &now);
	elapsed_ms = (now.tv_sec - tid->start.tv_sec) * 1000 + (now.tv_nsec - tid->start.tv_nsec) / 1000000;
	pthread_mutex_lock(&tid->logging);
	printf("%ld %d is debugging\n", elapsed_ms, tid->thread_id);
	pthread_mutex_unlock(&tid->logging);
	return ;
}

void	refactoring(t_thread *tid)
{
	struct timespec now;
	int				elapsed_ms;

	elapsed_ms = 0;
	usleep(tid->arg->refactor);
	clock_gettime(CLOCK_MONOTONIC, &now);
	elapsed_ms = (now.tv_sec - tid->start.tv_sec) * 1000 + (now.tv_nsec - tid->start.tv_nsec) / 1000000;
	pthread_mutex_lock(&tid->logging);
	printf("%d %d is refactoring\n", elapsed_ms, tid->thread_id);
	pthread_mutex_unlock(&tid->logging);
	return ;
}

void	*main_function(void *data)
{
	t_thread	*tid;
	t_time		time;
	double		elapsed_time;

	tid = (t_thread *)data;
	clock_gettime(CLOCK_MONOTONIC, &time.start);
	while (tid->completed_compiles != tid->arg->compiles_required)
	{
		clock_gettime(CLOCK_MONOTONIC, &time.end);
		elapsed_time = (time.end.tv_sec - time.start.tv_sec) * 1000 + (time.end.tv_nsec - time.start.tv_nsec) / 1000000;
		compile(tid);
		tid->completed_compiles++;
		debugging(tid);
		refactoring(tid);
		if (elapsed_time >= tid->arg->burnout)
		{
			pthread_mutex_lock(&tid->logging);
			fprintf(stderr, "%fl %d has burnt out\n",
				elapsed_time, tid->thread_id);
			pthread_mutex_unlock(&tid->logging);
			pthread_exit(NULL);
		}
	}
	pthread_mutex_lock(&tid->logging);
	printf("Thread %d done, Compilation done %d\n",
		tid->thread_id, tid->completed_compiles);
	pthread_mutex_unlock(&tid->logging);
	pthread_exit(NULL);
}
