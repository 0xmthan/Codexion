/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder_actions.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtaheri@student.42istanbul.com.tr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/19 23:03:44 by mtaheri           #+#    #+#             */
/*   Updated: 2026/07/31 23:42:41 by mtaheri          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	print_coder_action(t_coder *coder, enum e_coder_action action)
{
	t_time	time;

	pthread_mutex_lock(&coder->args->printf_mutex);
	if (action != burnout && burnout_check(coder))
		return (pthread_mutex_unlock(&coder->args->printf_mutex), 1);
	time = get_time(coder->args->start_time);
	if (action == debug)
		printf("%lld %d is debugging\n", time, coder->coder_id);
	else if (action == refactor)
		printf("%lld %d is refactoring\n", time, coder->coder_id);
	else if (action == compile)
		printf("%lld %d is compiling\n", time, coder->coder_id);
	else if (action == dongle)
		printf("%lld %d has taken a dongle\n", time, coder->coder_id);
	else if (action == burnout)
		printf("%lld %d burned out\n", time, coder->coder_id);
	pthread_mutex_unlock(&coder->args->printf_mutex);
	return (0);
}

int	coder_debug(t_coder *coder)
{
	if (burnout_check(coder) || print_coder_action(coder, debug))
		return (1);
	return (ft_wait(coder, coder->args->time_to_debug));
}

int	coder_refactor(t_coder *coder)
{
	if (burnout_check(coder) || print_coder_action(coder, refactor))
		return (1);
	return (ft_wait(coder, coder->args->time_to_refactor));
}

static int	single_coder_compile(t_coder *coder)
{
	pthread_mutex_lock(&coder->left_usb->lock);
	if (print_coder_action(coder, dongle))
		return (pthread_mutex_unlock(&coder->left_usb->lock), 1);
	while (!burnout_check(coder))
		usleep(500);
	pthread_mutex_unlock(&coder->left_usb->lock);
	return (1);
}

int	coder_compile(t_coder *coder)
{
	if (burnout_check(coder))
		return (1);
	if (coder->left_usb == coder->right_usb)
		return (single_coder_compile(coder));
	if (coder_take_dongles(coder))
		return (1);
	pthread_mutex_lock(&coder->compile_mutex);
	coder->last_compile = get_time(coder->args->start_time);
	coder->compile_count++;
	pthread_mutex_unlock(&coder->compile_mutex);
	if (print_coder_action(coder, compile))
		return (coder_release_dongles(coder), 1);
	if (ft_wait(coder, coder->args->time_to_compile))
		return (coder_release_dongles(coder), 1);
	return (coder_release_dongles(coder), 0);
}
