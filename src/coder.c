/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtaheri@student.42istanbul.com.tr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/11 23:15:02 by mtaheri           #+#    #+#             */
/*   Updated: 2026/07/19 20:02:05 by mtaheri          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
#include <pthread.h>
#include <stdio.h>

void	*coder_todo(void *v_coder)
{
	t_coder *coder = (t_coder *)v_coder;

	pthread_mutex_lock(&coder->args->printf_mutex);
	printf("%d\n", coder->coder_id);
	printf("test1 test2 test3\n");
	printf("test4 test5 test6\n");
	pthread_mutex_unlock(&coder->args->printf_mutex);
	return (NULL);
}
