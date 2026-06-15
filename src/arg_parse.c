/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   arg_parse.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtaheri@student.42istanbul.com.tr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/15 16:17:56 by mtaheri           #+#    #+#             */
/*   Updated: 2026/06/15 20:08:12 by mtaheri          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	parse_int(char *ch)
{
	int	res;
	int	digit;

	if (!*ch)
		return (-1);
	res = 0;
	while (*ch)
	{
		if (!(*ch >= '0' && *ch <= '9'))
			return (-1);
		digit = *ch - '0';
		if (res > (INT_MAX - digit) / 10)
			return (-1);
		res = res * 10 + digit;
		ch++;
	}
	return (res);
}

int	parse_args(int argc, char **argv, t_args *args)
{
	int		*argsP[7];
	int		i;

	if (argc != 9)
		return (1);
	argsP[0] = &args->number_of_coders;
	argsP[1] = &args->time_to_burnout;
	argsP[2] = &args->time_to_compile;
	argsP[3] = &args->time_to_debug;
	argsP[4] = &args->time_to_refactor;
	argsP[5] = &args->number_of_compiles_required;
	argsP[6] = &args->dongle_cooldown;

	i = 0;
	while (i < 7) {
		*argsP[i] = parse_int(argv[i + 1]);
		if (*argsP[i] == -1)
			return (1);
		i++;
	}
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
