/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   arg_parse.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtaheri@student.42istanbul.com.tr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/15 16:17:56 by mtaheri           #+#    #+#             */
/*   Updated: 2026/06/15 18:45:43 by mtaheri          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	parse_args(int argc, char **argv, t_args *args)
{
	if (argc != 9)
		return (1);
	(void) argv;
	(void) args;
	return (0);
}

void	parse_err(void)
{
	char	*msg;

	msg = RED "invalid args...\n\n"
		CYN "usage: " YEL "./codexion " RST
		"number_of_coders time_to_burnout time_to_compile"
		"time_to_debug\ntime_to_refactor number_of_compiles_required "
		"dongle_cooldown scheduler\n\n" RST
		"check the " CYN "README" RST " for details\n"
		"https://github.com/0xmthan/Codexion/blob/main/README.md\n";
	write(2, msg, strlen(msg));
}
