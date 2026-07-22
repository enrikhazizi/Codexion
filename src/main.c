/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ehazizi <ehazizi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/17 21:44:16 by ehazizi           #+#    #+#             */
/*   Updated: 2026/07/18 00:29:39 by ehazizi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int main(int ac, char *av[])
{
    t_arg args;
    pthread_t *coders;
    pthread_mutex_t *dongles;

    if (parse_args(ac, av) == 0)
        args = arguments(av);
    else
        return (-1);
    
    coders = init_coders(args);
    dongles = init_mutex(args);

    printf("%d", args.compile);
}