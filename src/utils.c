/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtaheri@student.42istanbul.com.tr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/20 00:17:14 by mtaheri           #+#    #+#             */
/*   Updated: 2026/08/01 00:30:01 by mtaheri          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static t_time	monotonic_time(t_time ns_per_unit)
{
	struct timespec	ts;

	clock_gettime(CLOCK_MONOTONIC, &ts);
	return (ts.tv_sec * (1000000000LL / ns_per_unit) + ts.tv_nsec / ns_per_unit);
}

t_time	get_time(t_time start_time)
{
	t_time	now;

	now = monotonic_time(1000000);
	if (start_time == -1)
		return (now);
	return (now - start_time);
}

int	ft_wait(t_coder *coder, int duration_ms)
{
	t_time	end;
	t_time	now;

	now = monotonic_time(1000);
	end = now + duration_ms * 1000LL;
	while (now < end)
	{
		if (burnout_check(coder))
			return (1);
		if (end - now > 500)
			usleep(500);
		else
			usleep(end - now);
		now = monotonic_time(1000);
	}
	return (0);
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
	if (usb_take_pair(first, second, coder))
		return (1);
	if (print_coder_action(coder, dongle) || print_coder_action(coder, dongle))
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
