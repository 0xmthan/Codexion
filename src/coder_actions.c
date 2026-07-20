/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder_actions.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtaheri@student.42istanbul.com.tr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/19 23:03:44 by mtaheri           #+#    #+#             */
/*   Updated: 2026/07/20 16:57:21 by mtaheri          ###   ########.fr       */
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

int	coder_compile(t_coder *coder)
{
	if (burnout_check(coder) || print_coder_action(coder, compile))
		return (1);
	return (usleep(coder->args->time_to_compile * 1000), 0);
}
