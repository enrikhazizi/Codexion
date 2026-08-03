/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   processes.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ehazizi <enrik.hazizi@learner.42.tech>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/26 23:50:31 by ehazizi           #+#    #+#             */
/*   Updated: 2026/08/03 18:31:28 by ehazizi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	compile(t_thread *tid)
{
	if (tid->dongle_left == tid->dongle_right)
		return ;
	if (tid->thread_id == tid->arg->n_coders - 1)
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
	while (!is_finished(tid))
	{
		compile(tid);
		pthread_mutex_lock(&tid->table->active_lock);
		tid->completed_compiles++;
		pthread_mutex_unlock(&tid->table->active_lock);
		debugging(tid);
		refactoring(tid);
	}
	print_log(tid, "finished working");
	pthread_exit(NULL);
}

static void	wake_dongles(t_table *table, int n)
{
	int	i;

	i = 0;
	while (i < n)
	{
		pthread_mutex_lock(&table->dongles[i].lock);
		pthread_cond_broadcast(&table->dongles[i].cond);
		pthread_mutex_unlock(&table->dongles[i].lock);
		i++;
	}
}

static int	check_burnout(t_thread *tid, int i)
{
	int	elapsed;

	pthread_mutex_lock(&tid[i].table->active_lock);
	elapsed = measure_time(&tid[i].table->program_start) - tid[i].compile_start;
	pthread_mutex_unlock(&tid[i].table->active_lock);
	if (elapsed >= tid[i].arg->burnout)
	{
		print_log(&tid[i], "burned out");
		pthread_mutex_lock(&tid[i].table->active_lock);
		tid[i].is_dead = 1;
		pthread_mutex_unlock(&tid[i].table->active_lock);
		return (1);
	}
	return (0);
}

static void	stop_simulation(t_thread *tid)
{
	int	i;

	i = 0;
	while (i < tid[0].arg->n_coders)
	{
		pthread_mutex_lock(&tid[i].table->active_lock);
		tid[i].is_finished = 1;
		pthread_mutex_unlock(&tid[i].table->active_lock);
		i++;
	}
	wake_dongles(tid[0].table, tid[0].arg->n_dongles);
}

void	*check_threads(void *data)
{
	t_thread	*tid;
	int			i;
	int			all_done;

	tid = (t_thread *)data;
	while (1)
	{
		i = 0;
		all_done = 1;
		while (i < tid[0].arg->n_coders)
		{
			pthread_mutex_lock(&tid[i].table->active_lock);
			if (tid[i].completed_compiles < tid[0].arg->compiles_required)
				all_done = 0;
			pthread_mutex_unlock(&tid[i].table->active_lock);
			if (check_burnout(tid, i))
				break ;
			i++;
		}
		usleep(1000);
		if (i < tid[0].arg->n_coders || all_done)
			break ;
	}
	stop_simulation(tid);
	pthread_exit(NULL);
}
