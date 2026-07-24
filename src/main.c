/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ehazizi <ehazizi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/17 21:44:16 by ehazizi           #+#    #+#             */
/*   Updated: 2026/07/22 20:26:12 by ehazizi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int main(int ac, char *av[])
{
    t_arg args;
    t_thread *data;
    pthread_t *philo;

    // Start program timer
    
    
    if (parse_args(ac, av) == 0)
        args = arguments(av);
    else
        return (-1);

    philo = init_coders(args);
    
    data = malloc(sizeof(t_thread) * args.n_coders);
    if (!data)
        return (0);
    
    clock_gettime(CLOCK_MONOTONIC, &data->start);
    // users.dongles = init_mutex(args);
    create_threads(&args, philo, data);
    join_threads(philo, args.n_coders);

    pthread_exit(NULL);
    // free(dongles);
}