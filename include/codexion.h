#ifndef CODEXION
#define CODEXION

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <pthread.h>

typedef struct s_arg
{
    int n_coders;
    int n_dongles;
    int burnout;
    int compile;
    int debug;
    int compiles_required;
    int dongle_cooldown;
    char *scheduler;
}t_arg;


t_arg arguments(char **arg_str);
int parse_args(int ac, char **av);
pthread_t *init_coders(t_arg arg);
pthread_mutex_t *init_mutex(t_arg arg);

#endif