#ifndef CODEXION
#define CODEXION

#define _XOPEN_SOURCE 600
#define _POSIX_C_SOURCE 199309L
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

// structer to keep time managment easier
typedef struct s_time 
{
    struct timespec start;
    struct timespec end;
}t_time;

// structer to store argument values
typedef struct s_arg
{
    int n_coders;
    int n_dongles;
    int burnout;
    int compile;
    int debug;
    int refactor;
    int compiles_required;
    int dongle_cooldown;
    char *scheduler;
}t_arg;


typedef struct s_table
{
    pthread_t *coders;
    pthread_mutex_t *dongles;
}t_tabel;

// Structer for thread data
typedef struct s_thread
{
    int thread_id;
    int completed_compiles;
    struct timespec start;
    t_arg *arg;
    pthread_mutex_t *logging;
    pthread_mutex_t *dongle_left;
    pthread_mutex_t *dongle_right;

}t_thread;

// Parser function
t_arg arguments(char **arg_str);
int parse_args(int ac, char **av);

// Initiator function
pthread_t *init_coders(t_arg arg);
pthread_mutex_t *init_mutex(t_arg arg);

// Main function
int create_threads(t_arg *args,t_tabel *coders, t_thread *data, pthread_mutex_t *logging);
int join_threads(pthread_t *coders, int n_coders);


//Processes 

void *main_function(void *data);
#endif
