/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtaheri@student.42istanbul.com.tr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/15 15:49:40 by mtaheri           #+#    #+#             */
/*   Updated: 2026/07/05 10:44:59 by mtaheri          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <unistd.h>
# include <string.h>
# include <stdbool.h>
# include <stdlib.h>
# include <stdio.h>
# include <limits.h>

# define RED "\033[31m"
# define YEL "\033[33m"
# define CYN "\033[36m"
# define RST "\033[0m"

enum e_scheduler
{
	fifo,
	edf
};

typedef struct s_args
{
	int					number_of_coders;
	int					time_to_burnout;
	int					time_to_compile;
	int					time_to_debug;
	int					time_to_refactor;
	int					number_of_compiles_required;
	int					dongle_cooldown;
	enum e_scheduler	scheduler;
}	t_args;

int		parse_args(int argc, char **argv, t_args *args);
int		parse_err(int err);
int		ft_strlen(char *str);

#endif