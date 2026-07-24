/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ehazizi <ehazizi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/17 23:22:09 by ehazizi           #+#    #+#             */
/*   Updated: 2026/07/24 19:58:11 by ehazizi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

t_arg arguments(char **arg_str)
{
    t_arg args;

    args.n_coders = atoi(arg_str[1]);
    args.n_dongles = args.n_coders;
    args.burnout = atoi(arg_str[2]) * 1000;
    args.compile = atoi(arg_str[3]) * 1000;
    args.debug = atoi(arg_str[4]) * 1000;
    args.refactor = atoi(arg_str[5]) * 1000;
    args.compiles_required = atoi(arg_str[6]);
    args.dongle_cooldown = atoi(arg_str[7]) * 1000;
    args.scheduler = arg_str[8];

    return (args);
}

int is_pos_num(char *str)
{
    int i;

    if (!str || !str[0])
        return (0);

    i = 0;
    while (str[i])
    {
        if (str[i] > '9' && str[i] < '0')
            return (0);
        i++;
    }
    return (1);
}

int parse_args(int ac, char **av)
{
    int i;

    if (ac != 9)
    {
        fprintf(stderr, "Usage: ./codexion n burnout compile debug "
            "refactor compiles cooldown scheduler\n");
        return (1);
    }
    i = 1;
    while (i < 8)
    {
        if (!is_pos_num(av[i]))
            return (1);
        i++;
    }
    if (strcmp("EDF", av[8]) != 0 && strcmp("FIFO", av[8]) != 0)
    {   
        fprintf(stderr, "Error: Input valid strategy\n");
        return(1);
    }
    return (0);
}