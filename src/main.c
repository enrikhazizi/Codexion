/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ehazizi <ehazizi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/17 21:44:16 by ehazizi           #+#    #+#             */
/*   Updated: 2026/07/24 20:06:24 by ehazizi          ###   ########.fr       */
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
    int i;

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
    i = 0;
    while(i < args.n_coders)
    {
        data[i].start = program_start;
        i++;
    }

    // Create and joing threads
    create_threads(&args, &coders, data, &logging);
    join_threads(coders.coders, args.n_coders);
    
    i = 0;
    while(i < args.n_dongles)
    {
        pthread_mutex_destroy(&coders.dongles[i]);
        i++;
    }
    
    free(coders.coders);
    free(coders.dongles);
    free(data);
    pthread_exit(NULL);

}