#include "codexion.h"

void	swap(t_node *a, t_node *b)
{
	t_node	temp;

	temp = *a;
	*a = *b;
	*b = temp;
}

void	init_heap(t_heap *queue, int size)
{
	queue->size = 0;
	queue->heap = malloc(sizeof(t_node) * size);
	if (!queue->heap)
		return ;
}


void print_log(t_thread *tid, char *msg)
{	

	pthread_mutex_lock(tid->logging);
	if (!tid->is_dead)
	{
		printf("%d %d %s\n", measure_time(&tid->program_start), tid->thread_id, msg);
	}
	else
		printf("%d %d has burnt out\n", measure_time(&tid->program_start), tid->thread_id);
	pthread_mutex_unlock(tid->logging);
}

int measure_time(struct timespec *time)
{
	struct timespec now;
	clock_gettime(CLOCK_MONOTONIC, &now);
	return (now.tv_sec - time->tv_sec) * 1000
             + (now.tv_nsec - time->tv_nsec) / 1000000; 
}