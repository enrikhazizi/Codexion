/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   queue.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ehazizi <enrik.hazizi@learner.42.tech>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/28 17:54:48 by ehazizi           #+#    #+#             */
/*   Updated: 2026/07/28 18:49:01 by ehazizi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"


void swap(int *a, int *b)
{
    int temp;

    temp = *a;
    *a = *b;
    *b = temp;
}

void heapify(t_heap *queue, int i)
{
    int smallest;
    int left;
    int right;
    int *heap;

    heap = queue->heap;
    smallest = i;
    left = 2 * i + 1;
    right = 2 * i + 2;

    if(left < queue->size && heap[left] > heap[smallest])
        smallest = left;
    if(right < queue->size && heap[right] > heap[smallest])
        smallest = right;
    
    if(smallest != i)
    {
        swap(&heap[i], &heap[smallest]);
        heapify(queue, smallest);
    }
}

void insert(t_heap *queue, int value)
{
    int *heap;
    int index;
    
    heap = queue->heap;
    index = queue->size;
    heap[queue->size] = value;
    queue->size++;
    
    while(index > 0 && heap[(index - 1) / 2] > heap[index])
    {
        swap(&heap[index], &heap[(index - 1) / 2]);
        index = (index - 1) / 2;
    }
}

void delete_value(t_heap *queue, int value)
{
    int *heap;
    int index;
    int i;

    heap = queue->heap;
    index = -1;
    i = 0;

    while(i < queue->size)
    {
        if (heap[i] == value)
        {
            index = i;
            break;
        }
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
    for (int i = 0; i < queue->size; i++)
        printf("%d ", queue->heap[i]);
    printf("\n");
}

int pop(t_heap *queue)
{
    int smallest;

    smallest = queue->heap[0];
    delete_value(queue, smallest);
    return smallest;
}

int main()
{
    t_heap queue;

    
    int values[] = {10, 3, 2, 4, 5, 1};
    int n = sizeof(values) / sizeof(values[0]);


    queue.size = 0;
    for (int i = 0; i < n; i++)
    {
        insert(&queue, values[i]);
        printf("Inserted %d into the min-heap: ", values[i]);
        display(&queue);
    }
    printf("\nRoot: %d\n", pop(&queue));
    display(&queue);
}