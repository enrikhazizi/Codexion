/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitoring.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ehazizi <enrik.hazizi@learner.42.tech>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/03 19:04:08 by ehazizi           #+#    #+#             */
/*   Updated: 2026/08/03 19:07:45 by ehazizi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	wake_dongles(t_table *table, int n)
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

int	check_burnout(t_thread *tid, int i)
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

void	stop_simulation(t_thread *tid)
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
