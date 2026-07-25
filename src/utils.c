/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtaheri@student.42istanbul.com.tr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/20 00:17:14 by mtaheri           #+#    #+#             */
/*   Updated: 2026/07/25 20:23:36 by mtaheri          ###   ########.fr       */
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

int	coder_take_dongles(t_coder *coder)
{
	t_usb	*first;
	t_usb	*second;

	if (coder->coder_id % 2 != 0)
	{
		first = coder->left_usb;
		second = coder->right_usb;
	}
	else
	{
		first = coder->right_usb;
		second = coder->left_usb;
	}
	if (usb_acquire(first, coder))
		return (1);
	if (print_coder_action(coder, dongle))
		return (usb_release(first, coder), 1);
	if (usb_acquire(second, coder))
		return (usb_release(first, coder), 1);
	if (print_coder_action(coder, dongle))
		return (usb_release(first, coder), usb_release(second, coder), 1);
	return (0);
}

void	coder_release_dongles(t_coder *coder)
{
	usb_release(coder->left_usb, coder);
	usb_release(coder->right_usb, coder);
}

int	join_all_threads(t_coder **coders)
{
	int		i;
	t_arg	*args;

	i = -1;
	args = coders[0]->args;
	while (++i < coders[0]->args->number_of_coders)
		if (pthread_join((*coders)[i].thread, NULL))
			return (1);
	if (pthread_join(*args->monitor_thread, NULL))
		return (1);
	return (0);
}

int	free_destroy(t_coder **coders)
{
	int		i;
	t_arg	*args;
	int		return_val;

	return_val = 0;
	args = coders[0]->args;
	i = -1;
	while (++i < args->number_of_coders)
		return_val += pthread_mutex_destroy(&(*coders)[i].compile_mutex);
	i = -1;
	while (++i < args->number_of_coders)
	{
		return_val += pthread_mutex_destroy(&args->usb_list[i].lock);
		return_val += pthread_cond_destroy(&args->usb_list[i].cond);
		free(args->usb_list[i].queue.items);
	}
	return_val += pthread_mutex_destroy(&args->have_burnout_mutex);
	return_val += pthread_mutex_destroy(&args->printf_mutex);
	free(args->monitor_thread);
	free(args->usb_list);
	free(*coders);
	return (return_val);
}
