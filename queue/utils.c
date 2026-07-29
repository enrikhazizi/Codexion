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
	struct timespec	now;
	long			elapsed_ms;
	
	elapsed_ms = 0;
	pthread_mutex_lock(tid->logging);
	if (!tid->is_dead)
	{
		clock_gettime(CLOCK_MONOTONIC, &now);
  		elapsed_ms = (now.tv_sec - tid->start.tv_sec) * 1000
             + (now.tv_nsec - tid->start.tv_nsec) / 1000000;
		printf("%ld %d %s\n", elapsed_ms, tid->thread_id, msg);
	}
	pthread_mutex_unlock(tid->logging);
}