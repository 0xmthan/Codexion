/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtaheri@student.42istanbul.com.tr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/11 20:21:27 by mtaheri           #+#    #+#             */
/*   Updated: 2026/07/11 23:08:44 by mtaheri          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	*coder_todo()
{
	printf("test\n");
	return (NULL);
}

static t_usb	*make_usb_list(int count)
{
	t_usb	*usb_list;
	int	i;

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

int	init_coders(t_arg args, t_coder **coders)
{
	int	i;
	t_usb *usb_list;

	*coders = malloc(args.number_of_coders * sizeof(t_coder));
	if (!(*coders))
		return (1);
	usb_list = make_usb_list(args.number_of_coders);
	if (!usb_list)
		return (1);
	i = -1;
	while (++i < args.number_of_coders)
	{
		(*coders)[i].coder_id = i;
		(*coders)[i].args = &args;
		(*coders)[i].left_usb = &usb_list[i];
		(*coders)[i].right_usb = &usb_list[(i + 1) % args.number_of_coders];
		pthread_create(&(*coders)[i].thread, NULL, coder_todo, NULL);
	}
	i = -1;
	while (++i < args.number_of_coders)
		pthread_join((*coders)[i].thread, NULL);
	return (0);
}
