/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pqueue.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtaheri@student.42istanbul.com.tr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/25 17:53:03 by mtaheri           #+#    #+#             */
/*   Updated: 2026/08/01 16:32:13 by mtaheri          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	higher_priority(t_request *a, t_request *b, enum e_scheduler s)
{
	if (s == fifo)
		return (a->seq < b->seq);
	if (a->deadline != b->deadline)
		return (a->deadline < b->deadline);
	return (a->seq < b->seq);
}

static void	sift_up(t_pqueue *pq, int i, enum e_scheduler s)
{
	int			parent;
	t_request	tmp;

	while (i > 0)
	{
		parent = (i - 1) / 2;
		if (!higher_priority(&pq->items[i], &pq->items[parent], s))
			break ;
		tmp = pq->items[i];
		pq->items[i] = pq->items[parent];
		pq->items[parent] = tmp;
		i = parent;
	}
}

static void	sift_down(t_pqueue *pq, int i, enum e_scheduler s)
{
	int			best;
	int			left;
	int			right;
	t_request	tmp;

	while (1)
	{
		best = i;
		left = i * 2 + 1;
		right = i * 2 + 2;
		if (left < pq->size
			&& higher_priority(&pq->items[left], &pq->items[best], s))
			best = left;
		if (right < pq->size
			&& higher_priority(&pq->items[right], &pq->items[best], s))
			best = right;
		if (best == i)
			break ;
		tmp = pq->items[i];
		pq->items[i] = pq->items[best];
		pq->items[best] = tmp;
		i = best;
	}
}

void	pqueue_push(t_pqueue *pq, t_request req, enum e_scheduler s)
{
	if (pq->size >= pq->capacity)
		return ;
	pq->items[pq->size] = req;
	pq->size++;
	sift_up(pq, pq->size - 1, s);
}

void	pqueue_pop(t_pqueue *pq, enum e_scheduler s)
{
	pq->size--;
	pq->items[0] = pq->items[pq->size];
	if (pq->size > 0)
		sift_down(pq, 0, s);
}
