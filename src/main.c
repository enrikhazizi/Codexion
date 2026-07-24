/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ehazizi <ehazizi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/17 21:44:16 by ehazizi           #+#    #+#             */
/*   Updated: 2026/07/24 19:49:47 by ehazizi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int main(int ac, char *av[])
{
    t_arg args;
    t_thread *data;
    t_tabel coders;
    struct timespec program_start;
    pthread_mutex_t logging;


    // Parse arguments into correct format    
    if (parse_args(ac, av) == 0)
        args = arguments(av);
    else
        return (-1);

    // Init mutex and threads
    pthread_mutex_init(&logging, NULL);
    coders.coders = init_coders(args);
    coders.dongles = init_mutex(args);
    
    // Allocate thread data
    data = malloc(sizeof(t_thread) * args.n_coders);
    if (!data)
        return (0);

        // Start program timer
    clock_gettime(CLOCK_MONOTONIC, &program_start);
    for (int i = 0; i < args.n_coders; i++)
        data[i].start = program_start;


    // Create and joing threads
    create_threads(&args, &coders, data, &logging);
    join_threads(coders.coders, args.n_coders);

    pthread_exit(NULL);
    free(data);
    // free(dongles);
}