/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtaheri@student.42istanbul.com.tr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/15 12:10:57 by mtaheri           #+#    #+#             */
/*   Updated: 2026/07/25 16:58:50 by mtaheri          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	main(int argc, char **argv)
{
	t_arg		args;
	t_coder		*coders;

	if (parse_err(parse_args(argc, argv, &args)))
		return (1);
	if (init_coders(&args, &coders))
		return (printf("Error on initialization of coders"), 1);
	if (init_monitor_thread(&args.monitor_thread, &coders))
		return (printf("Error on initialization of monitor"), 1);
	if (join_all_threads(&coders))
		return (printf("Error on pthread_join"), 1);
	if (free_destroy(&coders))
		return (printf("Error on destruction of mutexes"), 1);
	return (0);
}
