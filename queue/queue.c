/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   queue.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ehazizi <enrik.hazizi@learner.42.tech>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/28 17:54:48 by ehazizi           #+#    #+#             */
/*   Updated: 2026/08/03 20:41:42 by ehazizi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	higher_priority(t_node a, t_node b)
{
	// if (a.value == b.value)
	// 	return (a.tid < b.tid);
	return (a.value < b.value);
}

void	heapify(t_heap *queue, int i)
{
	int		smallest;
	int		left;
	int		right;
	t_node	*heap;

	heap = queue->heap;
	smallest = i;
	left = 2 * i + 1;
	right = 2 * i + 2;
	if (left < queue->size && higher_priority(heap[left],
			heap[smallest]))
		smallest = left;
	if (right < queue->size && higher_priority(heap[right],
			heap[smallest]))
		smallest = right;
	if (smallest != i)
	{
		swap(&heap[i], &heap[smallest]);
		heapify(queue, smallest);
	}
}

void	insert(t_heap *queue, t_node value)
{
	t_node	*heap;
	int		index;

	heap = queue->heap;
	index = queue->size;
	heap[queue->size] = value;
	queue->size++;
	while (index > 0 && higher_priority(heap[index],
			heap[(index - 1) / 2]))
	{
		swap(&heap[index], &heap[(index - 1) / 2]);
		index = (index - 1) / 2;
	}
}

void	delete_value(t_heap *queue, t_node value)
{
	t_node	*heap;
	int		index;
	int		i;

	heap = queue->heap;
	index = -1;
	i = 0;
	while (i < queue->size)
	{
		if (heap[i].tid == value.tid)
		{
			index = i;
			break ;
		}
		i++;
	}
	if (index == -1)
		return ;
	heap[index] = heap[queue->size - 1];
	queue->size--;
	heapify(queue, index);
	return ;
}

t_node	pop(t_heap *queue)
{
	t_node	smallest;

	smallest = queue->heap[0];
	delete_value(queue, smallest);
	return (smallest);
}
