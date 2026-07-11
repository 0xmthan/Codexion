/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtaheri@student.42istanbul.com.tr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/11 20:21:27 by mtaheri           #+#    #+#             */
/*   Updated: 2026/07/11 22:59:47 by mtaheri          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	*coder_todo()
{
	printf("test\n");
	return (NULL);
}

t_usb *make_usb(int id)
{
	t_usb *usb;

	usb = malloc(sizeof(t_usb));
	usb->usb_id = id;
	pthread_mutex_init(&usb->usb, NULL);
	return (usb);
}

int	init_coders(t_arg args, t_coder **coders)
{
	int	i;
	t_usb usb_list[args.number_of_coders];

	*coders = malloc(args.number_of_coders * sizeof(t_coder));
	i = -1;
	if (!(*coders))
		return (1);
	while (++i < args.number_of_coders)
	{
		usb_list[i] = *make_usb(i);
		(*coders)[i].coder_id = i;
		(*coders)[i].args = &args;
		pthread_create(&(*coders)[i].thread, NULL, coder_todo, NULL);
	}
	i = -1;
	while (++i < args.number_of_coders)
	{
		(*coders)[i].left_usb = usb_list[i];
		(*coders)[i].right_usb = usb_list[(i + 1) % args.number_of_coders];
		pthread_join((*coders)[i].thread, NULL);
	}
	return (0);
}
