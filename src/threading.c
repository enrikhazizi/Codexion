/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   threading.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ehazizi <enrik.hazizi@learner.42.tech>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/26 23:51:14 by ehazizi           #+#    #+#             */
/*   Updated: 2026/08/03 18:57:16 by ehazizi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

pthread_t	*init_coders(t_arg arg)
{
	pthread_t	*coders;

	coders = malloc(sizeof(pthread_t) * arg.n_coders);
	if (!coders)
		return (NULL);
	return (coders);
}

t_dongle	*init_mutex(t_arg arg)
{
	t_dongle	*dongles;
	int			i;

	dongles = malloc(sizeof(t_dongle) * arg.n_dongles);
	if (!dongles)
		return (NULL);
	i = 0;
	while (i < arg.n_dongles)
	{
		pthread_mutex_init(&dongles[i].lock, NULL);
		pthread_cond_init(&dongles[i].cond, NULL);
		dongles[i].available_at = 0;
		dongles[i].thread_id = -1;
		init_heap(&dongles[i].thread_queue, 2);
		i++;
	}
	return (dongles);
}

void	allocated_values(int t, t_thread *data, t_arg *args, t_table *table)
{
	data[t].table = table;
	data[t].compile_start = 0;
	data[t].is_dead = 0;
	data[t].is_finished = 0;
	data[t].thread_id = t + 1;
	data[t].arg = args;
	data[t].completed_compiles = 0;
	if (t == 0)
		data[t].dongle_left = &table->dongles[args->n_dongles - 1];
	else
		data[t].dongle_left = &table->dongles[t - 1];
	data[t].dongle_right = &table->dongles[t];
}

int	create_threads(t_arg *args, t_table *table,
	t_thread *data)
{
	long	t;
	int		rc;

	table->threads = data;
	t = 0;
	while (t < args->n_coders)
	{
		allocated_values(t, data, args, table);
		t++;
	}
	t = 0;
	while (t < args->n_coders)
	{
		rc = pthread_create(&table->coders[t], NULL, main_function, &data[t]);
		if (rc)
			return (1);
		t++;
	}
	rc = pthread_create(&table->monitoring, NULL, check_threads, data);
	if (rc)
		return (1);
	return (0);
}

int	join_threads(t_table *table, int n_coders)
{
	int	i;

	i = 0;
	while (i < n_coders)
	{
		pthread_join(table->coders[i], NULL);
		i++;
	}
	pthread_join(table->monitoring, NULL);
	return (0);
}
