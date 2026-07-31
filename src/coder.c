/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtaheri@student.42istanbul.com.tr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/11 23:15:02 by mtaheri           #+#    #+#             */
/*   Updated: 2026/08/01 00:36:45 by mtaheri          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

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
		usb_list[i].held = 0;
		usb_list[i].next_seq = 0;
		usb_list[i].available_at = 0;
		usb_list[i].queue.size = 0;
		usb_list[i].queue.capacity = count;
		usb_list[i].queue.items = malloc(sizeof(t_request) * count);
		if (!usb_list[i].queue.items)
			return (NULL);
		pthread_mutex_init(&usb_list[i].lock, NULL);
		pthread_cond_init(&usb_list[i].cond, NULL);
	}
	return (usb_list);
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

void	*coder_todo(void *v_coder)
{
	t_coder	*coder;

	coder = (t_coder *)v_coder;
	if (coder->args->number_of_coders > 1
		&& (coder->coder_id % 2 == 0
			|| coder->coder_id == coder->args->number_of_coders))
		ft_wait(coder, coder->args->time_to_compile / 2);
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

int	init_coders(t_arg *args, t_coder **coders)
{
	int		i;
	int		n;

	*coders = malloc(args->number_of_coders * sizeof(t_coder));
	if (!*coders)
		return (1);
	args->usb_list = make_usb_list(args->number_of_coders);
	if (!args->usb_list)
		return (1);
	pthread_mutex_init(&args->printf_mutex, NULL);
	pthread_mutex_init(&args->have_burnout_mutex, NULL);
	n = args->number_of_coders;
	i = -1;
	while (++i < n)
	{
		(*coders)[i].coder_id = i + 1;
		(*coders)[i].args = args;
		(*coders)[i].left_usb = &args->usb_list[i];
		(*coders)[i].right_usb = &args->usb_list[(i + 1) % n];
		(*coders)[i].compile_count = 0;
		(*coders)[i].last_compile = 0;
		pthread_mutex_init(&(*coders)[i].compile_mutex, NULL);
		pthread_create(&(*coders)[i].thread, NULL, coder_todo, &(*coders)[i]);
	}
	return (0);
}
