/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtaheri@student.42istanbul.com.tr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/15 15:49:40 by mtaheri           #+#    #+#             */
/*   Updated: 2026/07/09 19:10:20 by mtaheri          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <string.h>
# include <stdbool.h>
# include <stdio.h>
# include <limits.h>
# include <pthread.h>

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

typedef struct s_coder
{
	int			coder_id;
	pthread_t	thread;

}	t_coder;

int		parse_args(int argc, char **argv, t_args *args);
int		parse_err(int err);
int		ft_strlen(char *str);

#endif