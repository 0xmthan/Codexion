/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtaheri@student.42istanbul.com.tr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/21 13:04:59 by mtaheri           #+#    #+#             */
/*   Updated: 2026/07/21 15:39:32 by mtaheri          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void *monitor(void *arg)
{
    (void) arg;
    while (1) {
        printf("gg\n");
        usleep(2000000);
    }
}


int init_monitor_thread(pthread_t **monitor_thread, t_coder **coders)
{
    (void) coders;
    *monitor_thread = malloc(sizeof(pthread_t));
    if (!*monitor_thread)
        return (1);
    if (pthread_create(*monitor_thread, NULL, &monitor, NULL))
        return (1);
    return (0);
}
