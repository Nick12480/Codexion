/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mverzilo <mverzilo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/25 14:38:52 by mverzilo          #+#    #+#             */
/*   Updated: 2026/12/25 15:00:53 by mverzilo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/codexion.h"

static int	comes_first(t_request a, t_request b)
{
	if (a.key != b.key)
		return (a.key < b.key);
	return (a.coder_id < b.coder_id);
}

void	heap_push(t_heap *heap, t_request request)
{
	int	i;

	i = heap->size;
	heap->size++;
	while (i > 0 && comes_first(request, heap->items[(i - 1) / 2]))
	{
		heap->items[i] = heap->items[(i - 1) / 2];
		i = (i - 1) / 2;
	}
	heap->items[i] = request;
}

void	heap_pop(t_heap *heap)
{
	heap->size--;
	heap->items[0] = heap->items[heap->size];
}
