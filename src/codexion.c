/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtaheri@student.42istanbul.com.tr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/15 12:10:57 by mtaheri           #+#    #+#             */
/*   Updated: 2026/07/04 14:45:35 by mtaheri          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	main(int argc, char **argv)
{
	t_args	args;

	if (parse_err(parse_args(argc, argv, &args)))
		return (1);
	printf("%d\n", args.number_of_coders);
	printf("%d\n", args.scheduler);
	return (0);
}
