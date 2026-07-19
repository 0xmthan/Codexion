/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtaheri@student.42istanbul.com.tr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/11 23:15:02 by mtaheri           #+#    #+#             */
/*   Updated: 2026/07/20 00:28:55 by mtaheri          ###   ########.fr       */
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

void	*coder_todo(void *v_coder)
{
	t_coder	*coder;

	coder = (t_coder *)v_coder;
	while (1)
	{
		if (coder_debug(coder))
			break ;
	}
	return (NULL);
}
