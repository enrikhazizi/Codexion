/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ehazizi <ehazizi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/17 21:44:16 by ehazizi           #+#    #+#             */
/*   Updated: 2026/07/24 17:58:10 by ehazizi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int main(int ac, char *av[])
{
    t_arg args;
    t_thread *data;
    pthread_t *philo;
    struct timespec program_start;
    pthread_mutex_t logging;
    // Start program timer
    
    pthread_mutex_init(&logging, NULL);
    
    if (parse_args(ac, av) == 0)
        args = arguments(av);
    else
        return (-1);

    philo = init_coders(args);
    
    data = malloc(sizeof(t_thread) * args.n_coders);
    if (!data)
        return (0);
    


    clock_gettime(CLOCK_MONOTONIC, &program_start);
    for (int i = 0; i < args.n_coders; i++)
        data[i].start = program_start;
    // users.dongles = init_mutex(args);
    create_threads(&args, philo, data, &logging);
    join_threads(philo, args.n_coders);

    pthread_exit(NULL);
    // free(dongles);
}