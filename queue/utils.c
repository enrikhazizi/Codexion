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
	int time;

	
	pthread_mutex_lock(&tid->table->log_lock);
	time = measure_time(&tid->table->program_start);
	if (tid->is_dead)
	{
		pthread_mutex_unlock(&tid->table->log_lock);
		return ;
	}
	printf("%d %d %s\n", time , tid->thread_id, msg);

	pthread_mutex_unlock(&tid->table->log_lock);
}

int measure_time(struct timespec *time)
{
	struct timespec now;
	
	clock_gettime(CLOCK_MONOTONIC, &now);
	return (now.tv_sec - time->tv_sec) * 1000
             + (now.tv_nsec - time->tv_nsec) / 1000000; 
}

void cleanup(t_thread *data, t_table *table)
{
	int i;

	i = 0;
	while (i < data->arg->n_dongles)
	{
		pthread_mutex_destroy(&table->dongles[i].lock);
		pthread_cond_destroy(&table->dongles[i].cond);
		free(&table->dongles[i].thread_queue.heap);
		i++;
	}
	pthread_mutex_destroy(&table->active_lock);
	pthread_mutex_destroy(&table->log_lock);
	free(table->coders);

}

void start_cooldown(t_thread *coder)
{
	coder->dongle_left->on_cooldown = true;
	coder->dongle_right->on_cooldown = true;
}
