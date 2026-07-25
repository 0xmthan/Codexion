/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtaheri@student.42istanbul.com.tr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/11 23:15:02 by mtaheri           #+#    #+#             */
/*   Updated: 2026/07/25 14:06:48 by mtaheri          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
#include <stdio.h>

int	burnout_check(t_coder *coder)
{
	pthread_mutex_lock(&coder->args->have_burnout_mutex);
	if (coder->args->have_burnout == 1)
		return (pthread_mutex_unlock(&coder->args->have_burnout_mutex), 1);
	return (pthread_mutex_unlock(&coder->args->have_burnout_mutex), 0);
}

void	*coder_todo(void *v_coder)
{
	t_coder	*coder;

	coder = (t_coder *)v_coder;
	while (1)
	{
		if (burnout_check(coder))
			break ;
		if (coder_compile(coder))
			break ;
		if (coder_debug(coder))
			break ;
		if (coder_refactor(coder))
			break ;
	}
	return (NULL);
}

static t_usb	*make_usb_list(int count)
{
	t_usb	*usb_list;
	int		i;

	usb_list = malloc(count * sizeof(t_usb));
	if (!usb_list)
		return (NULL);
	i = -1;
	while (++i < count)
	{
		usb_list[i].usb_id = i;
		pthread_mutex_init(&usb_list[i].usb, NULL);
	}
	return (usb_list);
}

int	init_coders(t_arg *args, t_coder **coders)
{
	int		i;
	t_usb	*usb_list;

	*coders = malloc(args->number_of_coders * sizeof(t_coder));
	if (!(*coders))
		return (1);
	usb_list = make_usb_list(args->number_of_coders);
	if (!usb_list)
		return (1);
	pthread_mutex_init(&args->printf_mutex, NULL);
	pthread_mutex_init(&args->have_burnout_mutex, NULL);
	i = -1;
	while (++i < args->number_of_coders)
	{
		(*coders)[i].coder_id = i + 1;
		(*coders)[i].args = args;
		(*coders)[i].left_usb = &usb_list[i];
		(*coders)[i].right_usb = &usb_list[(i + 1) % args->number_of_coders];
		(*coders)[i].compile_count = 0;
		(*coders)[i].last_compile = -1;
		pthread_mutex_init(&(*coders)[i].compile_mutex, NULL);
		pthread_create(&(*coders)[i].thread, NULL, coder_todo, &(*coders)[i]);
	}
	return (0);
}
