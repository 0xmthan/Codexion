/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   arg_parse.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtaheri@student.42istanbul.com.tr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/15 16:17:56 by mtaheri           #+#    #+#             */
/*   Updated: 2026/08/01 15:34:36 by mtaheri          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	free_usb_list(t_usb *usb_list, int count)
{
	int	i;
	int	ret;

	ret = 0;
	i = -1;
	while (++i < count)
	{
		ret += pthread_mutex_destroy(&usb_list[i].lock);
		free(usb_list[i].queue.items);
	}
	free(usb_list);
	return (ret);
}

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

static int	parse_scheduler(char *ch, t_arg *args)
{
	if (!strcmp(ch, "fifo"))
		return (args->scheduler = fifo, 0);
	if (!strcmp(ch, "edf"))
		return (args->scheduler = edf, 0);
	return (8);
}

int	parse_args(int argc, char **argv, t_arg *args)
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
	if (args->number_of_coders <= 0)
		return (1);
	args->have_burnout = 0;
	args->start_time = get_time(-1);
	return (parse_scheduler(argv[8], args));
}

int	parse_err(int err)
{
	char	*msg[8];

	msg[0] = "Invalid number_of_coders\n";
	msg[1] = "Invalid time_to_burnout\n";
	msg[2] = "Invalid time_to_compile\n";
	msg[3] = "Invalid time_to_debug\n";
	msg[4] = "Invalid time_to_refactor\n";
	msg[5] = "Invalid number_of_compiles_required\n";
	msg[6] = "Invalid dongle_cooldown\n";
	msg[7] = "Invalid scheduler\n";
	if (err == -1)
		printf("usage: ./codexion number_of_coders time_to_burnout"
			" time_to_compile time_to_debug\n       time_to_refactor"
			" number_of_compiles_required dongle_cooldown scheduler\n");
	else if (err >= 1 && err <= 8)
		printf("%s", msg[err - 1]);
	return (err);
}
