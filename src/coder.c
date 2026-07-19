/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtaheri@student.42istanbul.com.tr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/11 23:15:02 by mtaheri           #+#    #+#             */
/*   Updated: 2026/07/19 22:58:46 by mtaheri          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
#include <pthread.h>
#include <stdio.h>

int	have_burnout(t_coder *coder)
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
	pthread_mutex_lock(&coder->args->printf_mutex);
	printf("%d\n", coder->coder_id);
	printf("test1 test2 test3\n");
	printf("test4 test5 test6\n");
	pthread_mutex_unlock(&coder->args->printf_mutex);
	return (NULL);
}
