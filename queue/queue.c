/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   queue.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ehazizi <enrik.hazizi@learner.42.tech>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/28 17:54:48 by ehazizi           #+#    #+#             */
/*   Updated: 2026/07/31 23:32:27 by ehazizi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"


void heapify(t_heap *queue, int i)
{
    int smallest;
    int left;
    int right;
    t_node *heap;

    heap = queue->heap;
    smallest = i;
    left = 2 * i + 1;
    right = 2 * i + 2;

    if(left < queue->size && heap[left].time_left < heap[smallest].time_left)
        smallest = left;
    if(right < queue->size && heap[right].time_left < heap[smallest].time_left)
        smallest = right;
    
    if(smallest != i)
    {
        swap(&heap[i], &heap[smallest]);
        heapify(queue, smallest);
    }
}

void insert(t_heap *queue, t_node value)
{
    t_node *heap;
    int index;
    
    heap = queue->heap;
    index = queue->size;
    heap[queue->size] = value;
    queue->size++;
    
    while(index > 0 && heap[(index - 1) / 2].time_left > heap[index].time_left)
    {
        swap(&heap[index], &heap[(index - 1) / 2]);
        index = (index - 1) / 2;
    }
}

void delete_value(t_heap *queue, t_node value)
{
    t_node *heap;
    int index;
    int i;

    heap = queue->heap;
    index = -1;
    i = 0;

    while(i < queue->size)
    {
        if (heap[i].thread_id == value.thread_id)
        {
            index = i;
            break;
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

void display(t_heap *queue)
{
    int i;
     
    i = 0;
    while (i < queue->size)
    {
        printf("(id:%d, t:%d) ", queue->heap[i].thread_id, queue->heap[i].time_left);
        i++;
    }
    printf("\n");
}

t_node pop(t_heap *queue)
{
    t_node smallest;

    smallest = queue->heap[0];
    delete_value(queue, smallest);
    return smallest;
}

