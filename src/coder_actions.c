/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder_actions.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtaheri@student.42istanbul.com.tr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/19 23:03:44 by mtaheri           #+#    #+#             */
/*   Updated: 2026/07/20 00:30:15 by mtaheri          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	print_coder_action(t_coder *coder, enum e_coder_action action)
{
	t_time	time;

	if (burnout_check(coder))
		return (1);
	pthread_mutex_lock(&coder->args->printf_mutex);
	time = get_time(coder->args->start_time);
	if (action == debug)
		printf("%lld %d is debugging\n", time, coder->coder_id);
	pthread_mutex_unlock(&coder->args->printf_mutex);
	return (0);
}

int	coder_debug(t_coder *coder)
{
	if (burnout_check(coder) || print_coder_action(coder, debug))
		return (1);
	return (usleep(coder->args->time_to_debug * 1000), 0);
}
