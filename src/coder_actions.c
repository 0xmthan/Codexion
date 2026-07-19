/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder_actions.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtaheri@student.42istanbul.com.tr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/19 23:03:44 by mtaheri           #+#    #+#             */
/*   Updated: 2026/07/19 23:42:53 by mtaheri          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "codexion.h"
#include <stdio.h>

int	print_coder_action(t_coder *coder, enum e_coder_action action)
{
    if (burnout_check(coder))
		return (1);
    pthread_mutex_lock(&coder->args->printf_mutex);
    if (action == debug)
        printf("xxx %d is debugging\n", coder->coder_id);
    pthread_mutex_unlock(&coder->args->printf_mutex);
    return (0);
}

int coder_debug(t_coder *coder)
{
    usleep(coder->args->time_to_debug * 1000);
    print_coder_action(coder, debug);
    return (0);
}