/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   processes.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ehazizi <enrik.hazizi@learner.42.tech>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/26 23:50:31 by ehazizi           #+#    #+#             */
/*   Updated: 2026/08/04 18:46:13 by ehazizi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	compile(t_thread *tid)
{
	if (tid->dongle_left == tid->dongle_right)
		return ;
	if (tid->thread_id == tid->arg->n_coders)
	{
		request_dongle(tid, tid->dongle_left);
		request_dongle(tid, tid->dongle_right);
	}
	else
	{
		request_dongle(tid, tid->dongle_right);
		request_dongle(tid, tid->dongle_left);
	}
	pthread_mutex_lock(&tid->table->active_lock);
	tid->compile_start = measure_time(&tid->table->program_start);
	pthread_mutex_unlock(&tid->table->active_lock);
	print_log(tid, "is compiling");
	usleep(tid->arg->compile);
	release_dongles(tid->dongle_left, tid);
	release_dongles(tid->dongle_right, tid);
	return ;
}

void	debugging(t_thread *tid)
{
	if (tid->dongle_left == tid->dongle_right)
		return ;
	print_log(tid, "is debugging");
	usleep(tid->arg->debug);
	return ;
}

void	refactoring(t_thread *tid)
{
	if (tid->dongle_left == tid->dongle_right)
		return ;
	print_log(tid, "is refactoring");
	usleep(tid->arg->refactor);
	return ;
}

void	*main_function(void *data)
{
	t_thread	*tid;

	tid = (t_thread *)data;
	while (!is_finished(tid))
	{
		compile(tid);
		if (!(tid->dongle_left == tid->dongle_right))
		{
			pthread_mutex_lock(&tid->table->active_lock);
			tid->completed_compiles++;
			pthread_mutex_unlock(&tid->table->active_lock);
		}
		debugging(tid);
		refactoring(tid);
	}
	pthread_exit(NULL);
}
