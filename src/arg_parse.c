/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   arg_parse.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtaheri@student.42istanbul.com.tr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/15 16:17:56 by mtaheri           #+#    #+#             */
/*   Updated: 2026/07/05 16:54:24 by mtaheri          ###   ########.fr       */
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

static int	parse_scheduler(char *ch, t_args *args)
{
	if (!strcmp(ch, "fifo"))
		return (args->scheduler = fifo, 0);
	if (!strcmp(ch, "edf"))
		return (args->scheduler = edf, 0);
	return (8);
}

int	parse_args(int argc, char **argv, t_args *args)
{
	int		*p_args[7];
	int		i;

	if (argc != 9)
		return (-1);
	p_args[0] = &args->number_of_coders;
	p_args[1] = &args->time_to_burnout;
	p_args[2] = &args->time_to_compile;
	p_args[3] = &args->time_to_debug;
	p_args[4] = &args->time_to_refactor;
	p_args[5] = &args->number_of_compiles_required;
	p_args[6] = &args->dongle_cooldown;
	i = 0;
	while (i < 7)
	{
		*p_args[i] = parse_int(argv[i + 1]);
		if (*p_args[i++] == -1)
			return (i);
	}
	return (parse_scheduler(argv[8], args));
}

int	parse_err(int err)
{
	static char	*msg[8] = {
		"Invalid number_of_coders\n",
		"Invalid time_to_burnout\n",
		"Invalid time_to_compile\n",
		"Invalid time_to_debug\n",
		"Invalid time_to_refactor\n",
		"Invalid number_of_compiles_required\n",
		"Invalid dongle_cooldown\n",
		"Invalid scheduler\n"
	};

	if (err == -1)
		write(1, "usage: ./codexion number_of_coders time_to_burnout "
			" time_to_compile time_to_debug\ntime_to_refactor"
			" number_of_compiles_required dongle_cooldown scheduler\n", 153);
	else if (err >= 1 && err <= 8)
		write(1, msg[err - 1], ft_strlen(msg[err - 1]) + 1);
	return (err);
}
