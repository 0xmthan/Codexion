/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtaheri@student.42istanbul.com.tr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/11 20:21:27 by mtaheri           #+#    #+#             */
/*   Updated: 2026/07/11 21:28:54 by mtaheri          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	init_coders(t_arg args, t_coder **coders)
{
	int	i;

	i = 0;
	(void) coders;
	while (i++ < args.number_of_coders)
		printf("init coder\n");
	return (0);
}
