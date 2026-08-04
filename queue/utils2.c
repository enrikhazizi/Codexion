/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ehazizi <enrik.hazizi@learner.42.tech>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/03 18:36:33 by ehazizi           #+#    #+#             */
/*   Updated: 2026/08/04 21:43:01 by ehazizi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	cleanup(t_thread *data, t_table *table)
{
	int	i;

	i = 0;
	while (i < data->arg->n_dongles)
	{
		pthread_mutex_destroy(&table->dongles[i].lock);
		pthread_cond_destroy(&table->dongles[i].cond);
		free(table->dongles[i].thread_queue.heap);
		i++;
	}
	pthread_mutex_destroy(&table->active_lock);
	pthread_mutex_destroy(&table->log_lock);
	free(table->coders);
	free(table->dongles);
	free(data);
}

int	is_finished(t_thread *tid)
{
	int	val;

	pthread_mutex_lock(&tid->table->active_lock);
	val = tid->is_finished;
	pthread_mutex_unlock(&tid->table->active_lock);
	return (val);
}

t_node	create_node(t_thread *tid)
{
	t_node		node;
	static int	counter;

	pthread_mutex_lock(&tid->table->active_lock);
	counter++;
	if (strcmp(tid->arg->scheduler, "edf") == 0)
		node = (t_node){tid->thread_id,
			tid->compile_start + tid->arg->burnout, counter};
	else
		node = (t_node){tid->thread_id, counter, counter};
	pthread_mutex_unlock(&tid->table->active_lock);
	return (node);
}
