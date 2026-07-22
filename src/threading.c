#include "codexion.h"

pthread_t *init_coders(t_arg arg)
{
    pthread_t *coders;

    coders = malloc(sizeof(pthread_t) * arg.n_coders);
    return (coders);
}

pthread_mutex_t *init_mutex(t_arg arg)
{
    pthread_mutex_t *dongles;
    int i;

    dongles = malloc(sizeof(pthread_mutex_t) * arg.n_dongles);
    i = 0;
    while(i < arg.n_dongles)
    {
        pthread_mutex_init(&dongles[i], NULL);
        i++;
    }
    
    return (dongles);
}