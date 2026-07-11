/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtaheri@student.42istanbul.com.tr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/11 20:21:27 by mtaheri           #+#    #+#             */
/*   Updated: 2026/07/11 22:37:44 by mtaheri          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
#include <pthread.h>
#include <stdio.h>

void	*coder_todo()
{
	printf("test\n");
	return (NULL);
}

int	init_coders(t_arg args, t_coder **coders)
{
	int	i;

	i = -1;
	*coders = malloc(args.number_of_coders * sizeof(t_coder));
	if (!(*coders))
		return (1);
	while (++i < args.number_of_coders)
	{
		pthread_create(&(*coders)[i].thread, NULL, coder_todo, NULL);
		printf("%d\n", i);
	}
	i = -1;
	while (++i < args.number_of_coders)
	{
		pthread_join((*coders)[i].thread, NULL);
	}
	return (0);
}
