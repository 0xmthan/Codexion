/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtaheri@student.42istanbul.com.tr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/15 12:10:57 by mtaheri           #+#    #+#             */
/*   Updated: 2026/07/21 14:22:12 by mtaheri          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	main(int argc, char **argv)
{
	t_arg		args;
	t_coder		*coders;
	pthread_t	*monitor_thread;

	if (parse_err(parse_args(argc, argv, &args)))
		return (1);
	if (init_coders(&args, &coders))
		return (1);
	if (init_monitor_thread(&monitor_thread, &coders))
		return (1);
	if (join_all_threads(&coders, monitor_thread))
		return (1);
	return (0);
}
