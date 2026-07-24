#include "codexion.h"



void debugging(t_thread *tid)
{
    struct timespec now;
    long            elapsed_ms;

    elapsed_ms = 0;
    usleep(tid->arg->debug);
    clock_gettime(CLOCK_MONOTONIC, &now);
    elapsed_ms = (now.tv_sec - tid->start.tv_sec) * 1000 + (now.tv_nsec - tid->start.tv_nsec) / 1000000;
    
    printf("%ld %d is debugging\n", elapsed_ms, tid->thread_id);

    return ;
}

void refactoring(t_thread *tid)
{
    struct timespec now;
    long            elapsed_ms;

    elapsed_ms = 0;
    usleep(tid->arg->refactor);
    clock_gettime(CLOCK_MONOTONIC, &now);
    elapsed_ms = (now.tv_sec - tid->start.tv_sec) * 1000 + (now.tv_nsec - tid->start.tv_nsec) / 1000000;
    
    printf("%ld %d is refactoring\n", elapsed_ms, tid->thread_id);
    return ;
}


void *main_function(void *data)
{
    t_thread        *tid;

    tid = (t_thread *) data;

    
    pthread_mutex_lock(tid->logging);
    debugging(tid);
    refactoring(tid);
    pthread_mutex_unlock(tid->logging);

    pthread_exit(NULL);
}
