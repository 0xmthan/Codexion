/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scheduler.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtaheri@student.42istanbul.com.tr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/25 17:59:32 by mtaheri           #+#    #+#             */
/*   Updated: 2026/07/26 12:51:34 by mtaheri          ###   ########.fr       */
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

static void	usb_wait(t_usb *usb, t_time wait_ms)
{
	struct timespec	ts;

	if (wait_ms > 20 || wait_ms < 0)
		wait_ms = 20;
	clock_gettime(CLOCK_REALTIME, &ts);
	ts.tv_sec += wait_ms / 1000;
	ts.tv_nsec += (wait_ms % 1000) * 1000000;
	ts.tv_sec += ts.tv_nsec / 1000000000;
	ts.tv_nsec %= 1000000000;
	pthread_cond_timedwait(&usb->cond, &usb->lock, &ts);
}

static void	usb_wait_turn(t_usb *usb, t_coder *coder, long long my_seq)
{
	t_time	remaining;

	while (!burnout_check(coder))
	{
		if (usb->held || usb->queue.items[0].seq != my_seq)
			usb_wait(usb, 20);
		else
		{
			remaining = usb->available_at
				- get_time(coder->args->start_time);
			if (remaining <= 0)
				break ;
			usb_wait(usb, remaining);
		}
	}
}

int	usb_take(t_usb *usb, t_coder *coder)
{
	t_request	req;
	long long	my_seq;

	req = build_request(coder);
	pthread_mutex_lock(&usb->lock);
	req.seq = usb->next_seq++;
	my_seq = req.seq;
	pqueue_push(&usb->queue, req, coder->args->scheduler);
	usb_wait_turn(usb, coder, my_seq);
	if (burnout_check(coder))
		return (pthread_mutex_unlock(&usb->lock), 1);
	pqueue_pop(&usb->queue, coder->args->scheduler);
	usb->held = 1;
	pthread_mutex_unlock(&usb->lock);
	return (0);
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
