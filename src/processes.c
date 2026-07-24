#include "codexion.h"



void *debugging(void *data)
{
    t_thread        *tid;
    struct timespec now;
    long            elapsed_ms;

    elapsed_ms = 0;
    tid = (t_thread *)data;
    // usleep(tid->arg->debug);
    clock_gettime(CLOCK_MONOTONIC, &now);
    elapsed_ms = (now.tv_sec - tid->start.tv_sec) * 1000 + (now.tv_nsec - tid->start.tv_nsec) / 1000000;
    
    printf("%ld %d is debugging\n", elapsed_ms, tid->thread_id);
    pthread_exit(NULL);
}

void *refactoring(void *data)
{
    t_thread        *tid;
    struct timespec now;
    long            elapsed_ms;

    elapsed_ms = 0;
    tid = (t_thread *)data;
    // usleep(tid->arg->debug);
    clock_gettime(CLOCK_MONOTONIC, &now);
    elapsed_ms = (now.tv_sec - tid->start.tv_sec) * 1000 + (now.tv_nsec - tid->start.tv_nsec) / 1000000;
    
    printf("%ld %d is refactoring\n", elapsed_ms, tid->thread_id);
    pthread_exit(NULL);
}


// void *main_function(void *data)
// {

// }