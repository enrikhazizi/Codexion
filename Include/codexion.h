/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ehazizi <enrik.hazizi@learner.42.tech>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/27 00:00:12 by ehazizi           #+#    #+#             */
/*   Updated: 2026/08/01 18:34:11 by ehazizi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# define _XOPEN_SOURCE 600
# define _POSIX_C_SOURCE 199309L
# define MAX 50
# include <stdbool.h>
# include <stdio.h>
# include <string.h>
# include <stdlib.h>
# include <pthread.h>
# include <unistd.h>
# include <time.h>

// Structure to keep time management easier
typedef struct s_time
{
	struct timespec	start;
	struct timespec	end;
}	t_time;

// prioity queue nodes
typedef struct s_node
{
	int thread_id;
	int time_left;
} t_node;

typedef struct s_dongle
{
	pthread_mutex_t lock;
	t_heap 			thread_queue[2];
	int 			timer;
	int				thread_id;
	bool			on_cooldown;
} t_dongle;

// Priority queue 
typedef struct s_heap
{
	t_node	*heap;
	int		size; 
} t_heap;

typedef struct s_arg
{
	int		n_coders;
	int		n_dongles;
	int		burnout;
	int		compile;
	int		debug;
	int		refactor;
	int		compiles_required;
	int		dongle_cooldown;
	char	*scheduler;
}	t_arg;

typedef struct s_table
{
	pthread_t		*coders;
	t_dongle		*dongles;
	struct timespec program_start;
	pthread_mutex_t active_lock;
	pthread_mutex_t log_lock;
	pthread_t		monitorig;
	
}	t_table;

// Structure for per-thread data
typedef struct s_thread
{
	int				is_dead;
	int				is_finished;
	int				thread_id;
	int				completed_compiles;
	int 			compile_start;
	struct timespec program_start;
	t_arg			*arg;
	pthread_mutex_t	*logging;
	t_dongle		*dongle_left;
	t_dongle		*dongle_right;
	pthread_mutex_t *active_lock;

}	t_thread;


void print_log(t_thread *tid, char *msg);
int measure_time(struct timespec *time);
void destroy_mutex(t_thread *data, t_table *table);
void start_cooldown(t_thread *coder);

// Priority queue
void	swap(t_node *a, t_node *b);
void	init_heap(t_heap *queue, int size);
void	insert(t_heap *queue, t_node value);
void	delete_value(t_heap *queue, t_node value);
void	heapify(t_heap *queue, int i);
void	display(t_heap *queue);
t_node	pop(t_heap *queue);

//edf
void request_edf(t_thread *thread, t_heap *heap);

// Parser function
t_arg			arguments(char **arg_str);
int				parse_args(int ac, char **av);

// Initiator function
pthread_t		*init_coders(t_arg arg);
t_dongle		*init_mutex(t_arg arg);

// Main function
int				create_threads(t_arg *args, t_table *table,
					t_thread *data);
int				join_threads(t_table *table, int n_coders);

// Process functions
void			*main_function(void *data);
void			*check_threads(void *data);

#endif
