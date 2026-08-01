/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtaheri@student.42istanbul.com.tr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/21 13:04:59 by mtaheri           #+#    #+#             */
/*   Updated: 2026/08/01 15:52:42 by mtaheri          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	burnout_check(t_coder *coder)
{
	pthread_mutex_lock(&coder->args->have_burnout_mutex);
	if (coder->args->have_burnout == 1)
		return (pthread_mutex_unlock(&coder->args->have_burnout_mutex), 1);
	return (pthread_mutex_unlock(&coder->args->have_burnout_mutex), 0);
}

static int	check_coder(t_coder *coder)
{
	t_arg	*args;

	args = coder->args;
	pthread_mutex_lock(&coder->compile_mutex);
	if (get_time(args->start_time)
		- coder->last_compile >= args->time_to_burnout)
	{
		pthread_mutex_lock(&coder->args->have_burnout_mutex);
		coder->args->have_burnout = 1;
		pthread_mutex_unlock(&coder->args->have_burnout_mutex);
		print_coder_action(coder, burnout);
		return (pthread_mutex_unlock(&coder->compile_mutex), 1);
	}
	return (pthread_mutex_unlock(&coder->compile_mutex), 0);
}

int	is_all_eaten_enough(t_coder **coders)
{
	int		i;
	int		coders_done;
	t_arg	*args;

	i = -1;
	coders_done = 0;
	args = coders[0]->args;
	while (++i < coders[0]->args->number_of_coders)
	{
		pthread_mutex_lock(&(*coders)[i].compile_mutex);
		if ((*coders)[i].compile_count >= args->number_of_compiles_required)
			coders_done++;
		pthread_mutex_unlock(&(*coders)[i].compile_mutex);
	}
	if (coders_done == args->number_of_coders)
	{
		pthread_mutex_lock(&args->have_burnout_mutex);
		args->have_burnout = 1;
		pthread_mutex_unlock(&args->have_burnout_mutex);
		return (1);
	}
	return (0);
}

static void	*monitor(void *v_coders)
{
	t_coder	*coders;
	int		i;

	coders = *(t_coder **)v_coders;
	while (1)
	{
		i = -1;
		while (++i < coders[0].args->number_of_coders)
			if (check_coder(&coders[i]))
				return (NULL);
		if (is_all_eaten_enough(&coders))
			break ;
		usleep(1000);
	}
	return (NULL);
}

int	init_monitor_thread(pthread_t **monitor_thread, t_coder **coders)
{
	*monitor_thread = malloc(sizeof(pthread_t));
	if (!*monitor_thread)
		return (1);
	if (pthread_create(*monitor_thread, NULL, &monitor, coders))
		return (1);
	return (0);
}
