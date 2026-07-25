/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtaheri@student.42istanbul.com.tr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/20 00:17:14 by mtaheri           #+#    #+#             */
/*   Updated: 2026/07/25 14:24:06 by mtaheri          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

t_time	get_time(t_time start_time)
{
	struct timespec	ts;

	clock_gettime(CLOCK_MONOTONIC, &ts);
	if (start_time == -1)
		return (ts.tv_sec * 1000LL + ts.tv_nsec / 1000000);
	else
		return (ts.tv_sec * 1000LL + ts.tv_nsec / 1000000 - start_time);
}

void	coder_take_dongles(t_coder *coder)
{
	if (coder->coder_id % 2 != 0)
	{
		pthread_mutex_lock(&coder->left_usb->usb);
		print_coder_action(coder, dongle);
		pthread_mutex_lock(&coder->right_usb->usb);
		print_coder_action(coder, dongle);
	}
	else
	{
		pthread_mutex_lock(&coder->right_usb->usb);
		print_coder_action(coder, dongle);
		pthread_mutex_lock(&coder->left_usb->usb);
		print_coder_action(coder, dongle);
	}
}

void	coder_release_dongles(t_coder *coder)
{
	pthread_mutex_unlock(&coder->left_usb->usb);
	pthread_mutex_unlock(&coder->right_usb->usb);
}

int	join_all_threads(t_coder **coders, pthread_t *monitor_thread)
{
	int	i;

	i = -1;
	while (++i < coders[0]->args->number_of_coders)
		if (pthread_join((*coders)[i].thread, NULL))
			return (1);
	if (pthread_join(*monitor_thread, NULL))
		return (1);
	return (0);
}
