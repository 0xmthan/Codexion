/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder_actions.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtaheri@student.42istanbul.com.tr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/19 23:03:44 by mtaheri           #+#    #+#             */
/*   Updated: 2026/07/25 12:06:48 by mtaheri          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	print_coder_action(t_coder *coder, enum e_coder_action action)
{
	t_time	time;

	if (action != burnout)
		if (burnout_check(coder))
			return (1);
	pthread_mutex_lock(&coder->args->printf_mutex);
	time = get_time(coder->args->start_time);
	if (action == debug)
		printf("%lld %d is debugging\n", time, coder->coder_id);
	else if (action == refactor)
		printf("%lld %d is refactoring\n", time, coder->coder_id);
	else if (action == compile)
		printf("%lld %d is compiling\n", time, coder->coder_id);
	else if (action == dongle)
		printf("%lld %d has taken a dongle\n", time, coder->coder_id);
	else if (action == dongle_x2)
	{
		printf("%lld %d has taken a dongle\n", time, coder->coder_id);
		printf("%lld %d has taken a dongle\n", time, coder->coder_id);
	}
	else if (action == burnout)
		printf("%lld %d burned out\n", time, coder->coder_id);
	pthread_mutex_unlock(&coder->args->printf_mutex);
	return (0);
}

int	coder_debug(t_coder *coder)
{
	if (burnout_check(coder) || print_coder_action(coder, debug))
		return (1);
	return (usleep(coder->args->time_to_debug * 1000), 0);
}

int	coder_refactor(t_coder *coder)
{
	if (burnout_check(coder) || print_coder_action(coder, refactor))
		return (1);
	return (usleep(coder->args->time_to_refactor * 1000), 0);
}

static int	single_coder_compile(t_coder *coder)
{
	pthread_mutex_lock(&coder->left_usb->usb);
	if (print_coder_action(coder, dongle))
		return (pthread_mutex_unlock(&coder->left_usb->usb), 1);
	while (!burnout_check(coder))
		usleep(500);
	pthread_mutex_unlock(&coder->left_usb->usb);
	return (1);
}

int	coder_compile(t_coder *coder)
{
	if (burnout_check(coder))
		return (1);
	if (coder->left_usb == coder->right_usb)
		return (single_coder_compile(coder));
	if (coder->coder_id % 2 != 0)
	{
		pthread_mutex_lock(&coder->left_usb->usb);
		pthread_mutex_lock(&coder->right_usb->usb);
	}
	else
	{
		pthread_mutex_lock(&coder->right_usb->usb);
		pthread_mutex_lock(&coder->left_usb->usb);
	}
	print_coder_action(coder, dongle_x2);
	usleep(coder->args->time_to_compile * 1000);
	pthread_mutex_lock(&coder->compile_mutex);
	coder->last_compile = get_time(coder->args->start_time);
	coder->compile_count++;
	pthread_mutex_unlock(&coder->compile_mutex);
	if (print_coder_action(coder, compile))
		return (1);
	usleep(coder->args->dongle_cooldown * 1000);
	pthread_mutex_unlock(&coder->left_usb->usb);
	return (pthread_mutex_unlock(&coder->right_usb->usb), 0);
}
