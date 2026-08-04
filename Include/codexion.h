/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ehazizi <enrik.hazizi@learner.42.tech>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/27 00:00:12 by ehazizi           #+#    #+#             */
/*   Updated: 2026/08/05 00:17:14 by ehazizi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# define _XOPEN_SOURCE 600
# define _POSIX_C_SOURCE 199309L
# include <stdbool.h>
# include <stdio.h>
# include <string.h>
# include <stdlib.h>
# include <pthread.h>
# include <unistd.h>
# include <time.h>

// prioity queue nodes
typedef struct s_node
{
	int	tid;
	int	value;
	int	tie;
}	t_node;

// Priority queue 
typedef struct s_heap
{
	t_node	*heap;
	int		size;
}	t_heap;

typedef struct s_dongle
{
	pthread_mutex_t	lock;
	pthread_cond_t	cond;
	t_heap			thread_queue;
	int				thread_id;
	int				available_at;
}	t_dongle;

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

typedef struct s_thread	t_thread;

typedef struct s_table
{
	pthread_t		*coders;
	t_dongle		*dongles;
	t_thread		*threads;
	struct timespec	program_start;
	pthread_mutex_t	active_lock;
	pthread_mutex_t	log_lock;
	pthread_t		monitoring;

}	t_table;

typedef struct s_thread
{
	int				is_dead;
	int				is_finished;
	int				thread_id;
	int				completed_compiles;
	int				compile_start;
	t_arg			*arg;
	t_dongle		*dongle_left;
	t_dongle		*dongle_right;
	t_table			*table;

}	t_thread;

void			wake_dongles(t_table *table, int n);
int				check_burnout(t_thread *tid, int i);
void			stop_simulation(t_thread *tid);
void			print_log(t_thread *tid, char *msg);
int				measure_time(struct timespec *time);
void			cleanup(t_thread *data, t_table *table);
int				is_finished(t_thread *tid);
t_node			create_node(t_thread *tid);
int				higher_priority(t_node a, t_node b);
void			make_deadline(struct timespec *ts, int ms_from_now);
void			release_dongles(t_dongle *d, t_thread *tid);
void			acquire_dongle(t_thread *tid, t_dongle *d);
void			request_dongle(t_thread *tid, t_dongle *d);
bool			can_take(t_thread *tid, t_dongle *d);
void			enqueue_dongle(t_thread *tid, t_dongle *d, t_node node);
void			get_dongle_order(t_thread *tid, t_dongle **first,
					t_dongle **second);
// Priority queue
void			swap(t_node *a, t_node *b);
void			init_heap(t_heap *queue, int size);
void			insert(t_heap *queue, t_node value);
void			delete_value(t_heap *queue, t_node value);
void			heapify(t_heap *queue, int i);
t_node			pop(t_heap *queue);

void			request_dongle(t_thread *tid, t_dongle *d);
void			release_dongles(t_dongle *d, t_thread *tid);
void			take_dongles(t_thread *tid);
int				is_priority(t_thread *tid);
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
