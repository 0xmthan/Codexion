/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scheduler.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtaheri@student.42istanbul.com.tr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/25 17:59:32 by mtaheri           #+#    #+#             */
/*   Updated: 2026/08/01 01:24:04 by mtaheri          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	usb_register_pair(t_usb *first, t_usb *second, t_coder *coder,
	long long *seq)
{
	t_request	req;

	req.coder = coder;
	pthread_mutex_lock(&coder->compile_mutex);
	req.deadline = coder->last_compile + coder->args->time_to_burnout;
	pthread_mutex_unlock(&coder->compile_mutex);
	pthread_mutex_lock(&first->lock);
	pthread_mutex_lock(&second->lock);
	seq[0] = first->next_seq++;
	req.seq = seq[0];
	pqueue_push(&first->queue, req, coder->args->scheduler);
	seq[1] = second->next_seq++;
	req.seq = seq[1];
	pqueue_push(&second->queue, req, coder->args->scheduler);
	pthread_mutex_unlock(&second->lock);
	pthread_mutex_unlock(&first->lock);
}

static int	usb_ready(t_usb *usb, long long seq, t_coder *coder)
{
	return (!usb->held && usb->queue.items[0].seq == seq
		&& get_time(coder->args->start_time) >= usb->available_at);
}

static int	try_take_pair(t_usb *first, t_usb *second, t_coder *coder,
	long long *seq)
{
	int	ready;

	pthread_mutex_lock(&first->lock);
	pthread_mutex_lock(&second->lock);
	ready = usb_ready(first, seq[0], coder) && usb_ready(second, seq[1], coder);
	if (ready)
	{
		pqueue_pop(&first->queue, coder->args->scheduler);
		pqueue_pop(&second->queue, coder->args->scheduler);
		first->held = 1;
		second->held = 1;
	}
	pthread_mutex_unlock(&second->lock);
	pthread_mutex_unlock(&first->lock);
	return (ready);
}

int	usb_take_pair(t_usb *first, t_usb *second, t_coder *coder)
{
	long long	seq[2];

	usb_register_pair(first, second, coder, seq);
	while (!burnout_check(coder))
	{
		if (try_take_pair(first, second, coder, seq))
			return (0);
		usleep(200);
	}
	return (1);
}

void	usb_release(t_usb *usb, t_coder *coder)
{
	pthread_mutex_lock(&usb->lock);
	usb->held = 0;
	usb->available_at = get_time(coder->args->start_time)
		+ coder->args->dongle_cooldown;
	pthread_mutex_unlock(&usb->lock);
}
