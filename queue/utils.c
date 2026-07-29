#include "codexion.h"

void	swap(t_node *a, t_node *b)
{
	t_node	temp;

	temp = *a;
	*a = *b;
	*b = temp;
}

void	init_heap(t_node *queue, int size)
{
	queue = malloc(sizeof(t_node) * size);

	return (queue);
}