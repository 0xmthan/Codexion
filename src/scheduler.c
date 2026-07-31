/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scheduler.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtaheri@student.42istanbul.com.tr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/25 17:59:32 by mtaheri           #+#    #+#             */
/*   Updated: 2026/07/31 20:15:21 by mtaheri          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static t_request	build_request(t_coder *coder)
{
	t_request	req;

	req.coder = coder;
	pthread_mutex_lock(&coder->compile_mutex);
	req.deadline = coder->last_compile + coder->args->time_to_burnout;
	pthread_mutex_unlock(&coder->compile_mutex);
	return (req);
}

static long long	usb_register(t_usb *usb, t_request req, t_coder *coder)
{
	pthread_mutex_lock(&usb->lock);
	req.seq = usb->next_seq++;
	pqueue_push(&usb->queue, req, coder->args->scheduler);
	pthread_mutex_unlock(&usb->lock);
	return (req.seq);
}

static int	usb_ready(t_usb *usb, long long seq, t_coder *coder)
{
	return (!usb->held && usb->queue.items[0].seq == seq
		&& get_time(coder->args->start_time) >= usb->available_at);
}

static int	try_take_pair(t_usb *first, t_usb *second, t_coder *coder,
	long long seq_f, long long seq_s)
{
	int	ready;

	pthread_mutex_lock(&first->lock);
	pthread_mutex_lock(&second->lock);
	ready = usb_ready(first, seq_f, coder) && usb_ready(second, seq_s, coder);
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
	t_request	req;
	long long	seq_f;
	long long	seq_s;

	req = build_request(coder);
	seq_f = usb_register(first, req, coder);
	seq_s = usb_register(second, req, coder);
	while (!burnout_check(coder))
	{
		if (try_take_pair(first, second, coder, seq_f, seq_s))
			return (0);
		usleep(1000);
	}
	return (1);
}

void	usb_release(t_usb *usb, t_coder *coder)
{
	pthread_mutex_lock(&usb->lock);
	usb->held = 0;
	usb->available_at = get_time(coder->args->start_time)
		+ coder->args->dongle_cooldown;
	pthread_cond_broadcast(&usb->cond);
	pthread_mutex_unlock(&usb->lock);
}
