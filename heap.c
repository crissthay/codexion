/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tmontezu <tmontezu@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/21 14:56:02 by tmontezu          #+#    #+#             */
/*   Updated: 2026/12/16 17:29:37 by tmontezu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codex.h"

static int	req_less(t_req *a, t_req *b)
{
	if (a->key != b->key)
		return (a->key < b->key);
	return (a->id < b->id);
}

static void	req_swap(t_req *a, t_req *b)
{
	t_req	tmp;

	tmp = *a;
	*a = *b;
	*b = tmp;
}

void	heap_push(t_heap *heap, long key, int id)
{
	heap->items[heap->size].key = key;
	heap->items[heap->size].id = id;
	heap->size++;
	if (heap->size == 2 && heap->items[0].key > key)
		req_swap(&heap->items[0], &heap->items[1]);
}

void	heap_pop(t_heap *heap)
{
	int	i;
	int	c;

	heap->size--;
	heap->items[0] = heap->items[heap->size];
	i = 0;
	while (2 * i + 1 < heap->size)
	{
		c = 2 * i + 1;
		if (c + 1 < heap->size && req_less(&heap->items[c + 1],
				&heap->items[c]))
			c++;
		if (!req_less(&heap->items[c], &heap->items[i]))
			break ;
		req_swap(&heap->items[c], &heap->items[i]);
		i = c;
	}
}
