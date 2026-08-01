/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ehazizi <enrik.hazizi@learner.42.tech>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/26 23:50:54 by ehazizi           #+#    #+#             */
/*   Updated: 2026/08/01 18:29:20 by ehazizi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "codexion.h"

int main(int ac, char *av[])
{
	t_arg			args;
	t_thread		*data;
	t_table			table;
	int				i;

	// Parse arguments into correct format    
	if (parse_args(ac, av) == 0)
		args = arguments(av);
	else
		return (-1);
	
		// Init mutex and threads
	table.coders = init_coders(args);
	table.dongles = init_mutex(args);
	pthread_mutex_init(&table.log_lock, NULL);
	pthread_mutex_init(&table.active_lock, NULL);
	// Allocate thread data
	data = malloc(sizeof(t_thread) * args.n_coders);
	if (!data)
		return (0);
	
	// Start program timer
	clock_gettime(CLOCK_MONOTONIC, &table.program_start);
	i = 0;
	while (i < args.n_coders)
		data[i++].program_start = table.program_start;

	// Create and join threads
	create_threads(&args, &table, data);
	join_threads(&table, args.n_coders);

	destroy_mutex(data, &table);
	free(table.coders);
	free(table.dongles);
	free(data);
	pthread_exit(NULL);
	return (1);
}
