/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   threading.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ehazizi <enrik.hazizi@learner.42.tech>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/26 23:51:14 by ehazizi           #+#    #+#             */
/*   Updated: 2026/07/28 18:42:02 by ehazizi          ###   ########.fr       */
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


pthread_mutex_t	*init_mutex(t_arg arg)
{
	pthread_mutex_t	*dongles;
	int				i;

	dongles = malloc(sizeof(pthread_mutex_t) * arg.n_dongles);
	if (!dongles)
		return (NULL);
	i = 0;
	while (i < arg.n_dongles)
	{
		pthread_mutex_init(&dongles[i], NULL);
		i++;
	}
	return (dongles);
}

int	create_threads(t_arg *args, t_table *table,
	t_thread *data)
{
	long	t;
	int		rc;

	t = 0;
	while (t < args->n_coders)
	{
		data[t].is_dead = 0;
		data[t].thread_id = t;
		data[t].arg = args;
		data[t].logging = &table->log_lock;
		data[t].completed_compiles = 0;
		if (t == 0)
			data[t].dongle_left = &table->dongles[args->n_dongles - 1];
		else
			data[t].dongle_left = &table->dongles[t - 1];
		data[t].dongle_right = &table->dongles[t];
		rc = pthread_create(&table->coders[t], NULL, main_function, &data[t]);
		if (rc)
			return (1);
		
		t++;
	}
	rc = pthread_create(&table->monitorig, NULL, check_threads, data);
	if (rc)
		return (1);
	return (0);
}

int	join_threads(pthread_t *coders, int n_coders)
{
	int	i;

	i = 0;
	while (i < n_coders)
	{
		pthread_join(coders[i], NULL);
		i++;
	}
	return (0);
}
