#include "codexion.h"

void compile(t_thread *tid)
{
    struct timespec now;
    long            elapsed_ms;
    pthread_mutex_t cooldown;

    pthread_mutex_init(&cooldown, NULL);
    elapsed_ms = 0;

    // lock the cooldown
    pthread_mutex_lock(&cooldown);

    pthread_mutex_lock(tid->dongle_left);
    pthread_mutex_lock(tid->dongle_right);

    clock_gettime(CLOCK_MONOTONIC, &now);
    elapsed_ms = (now.tv_sec - tid->start.tv_sec) * 1000 + (now.tv_nsec - tid->start.tv_nsec) / 1000000;
    
    // Logging 
    pthread_mutex_lock(tid->logging);
    printf("%ld %d is compiling\n", elapsed_ms, tid->thread_id);
    pthread_mutex_unlock(tid->logging);
    
    pthread_mutex_unlock(tid->dongle_left);
    pthread_mutex_unlock(tid->dongle_right);
    // Start cooldown
    usleep(tid->arg->dongle_cooldown);
    pthread_mutex_unlock(&cooldown);
    
    return ; 
}

void debugging(t_thread *tid)
{
    struct timespec now;
    long            elapsed_ms;

    elapsed_ms = 0;
    usleep(tid->arg->debug);
    clock_gettime(CLOCK_MONOTONIC, &now);
    elapsed_ms = (now.tv_sec - tid->start.tv_sec) * 1000 + (now.tv_nsec - tid->start.tv_nsec) / 1000000;
    
    pthread_mutex_lock(tid->logging);
    printf("%ld %d is debugging\n", elapsed_ms, tid->thread_id);
    pthread_mutex_unlock(tid->logging);
    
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
    
    pthread_mutex_lock(tid->logging);
    printf("%ld %d is refactoring\n", elapsed_ms, tid->thread_id);
    pthread_mutex_unlock(tid->logging);
    return ;
}


void *main_function(void *data)
{
    t_thread        *tid;

    tid = (t_thread *) data;

    while(tid->completed_compiles != tid->arg->compiles_required)
    {
        compile(tid);
        tid->completed_compiles++;
        debugging(tid);
        refactoring(tid);
    }
    printf("Thread %d done, Compilation done %d\n", tid->thread_id, tid->completed_compiles);
    pthread_exit(NULL);
}
