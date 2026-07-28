/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ehazizi <enrik.hazizi@learner.42.tech>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/26 23:50:54 by ehazizi           #+#    #+#             */
/*   Updated: 2026/07/26 23:50:54 by ehazizi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "codexion.h"

int main(int ac, char *av[])
{
	t_arg			args;
	t_thread		*data;
	t_table			table;
	struct timespec	program_start;
	pthread_mutex_t	logging;
	int				i;

	// Parse arguments into correct format    
	if (parse_args(ac, av) == 0)
		args = arguments(av);
	else
		return (-1);
	// Init mutex and threads
	pthread_mutex_init(&logging, NULL);
	table.coders = init_coders(args);
	table.dongles = init_mutex(args);
	
	// Allocate thread data
	data = malloc(sizeof(t_thread) * args.n_coders);
	if (!data)
		return (0);
	// Start program timer
	clock_gettime(CLOCK_MONOTONIC, &program_start);
	i = 0;
	while (i < args.n_coders)
	{
		data[i].start = program_start;
		i++;
	}
	// Create and join threads
	create_threads(&args, &table, data, &logging);
	join_threads(table.coders, args.n_coders);
	i = 0;
	while (i < args.n_dongles)
	{
		pthread_mutex_destroy(&table.dongles[i]);
		i++;
	}
	free(table.coders);
	free(table.dongles);
	free(data);
	pthread_exit(NULL);
}
