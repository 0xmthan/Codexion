/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtaheri@student.42istanbul.com.tr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/15 15:49:40 by mtaheri           #+#    #+#             */
/*   Updated: 2026/07/25 16:56:42 by mtaheri          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <string.h>
# include <stdbool.h>
# include <stdio.h>
# include <limits.h>
# include <pthread.h>
# include <stdlib.h>
# include <unistd.h> // usleep

typedef long long	t_time;

enum e_scheduler
{
	fifo,
	edf
};

enum e_coder_action
{
	debug,
	refactor,
	compile,
	dongle,
	burnout
};

typedef struct s_usb
{
	int				usb_id;
	pthread_mutex_t	usb;
}	t_usb;

typedef struct s_arg
{
	int					number_of_coders;
	int					time_to_burnout;
	int					time_to_compile;
	int					time_to_debug;
	int					time_to_refactor;
	int					number_of_compiles_required;
	int					dongle_cooldown;
	int					have_burnout;
	t_usb				*usb_list;
	t_time				start_time;
	enum e_scheduler	scheduler;
	pthread_t			*monitor_thread;
	pthread_mutex_t		printf_mutex;
	pthread_mutex_t		have_burnout_mutex;
}	t_arg;

typedef struct s_coder
{
	int				coder_id;
	int				compile_count;
	t_usb			*left_usb;
	t_usb			*right_usb;
	t_arg			*args;
	t_time			last_compile;
	pthread_mutex_t	compile_mutex;
	pthread_t		thread;
}	t_coder;

int		parse_args(int argc, char **argv, t_arg *args);
int		init_coders(t_arg *args, t_coder **coders);
void	*coder_todo(void *coder);
int		parse_err(int err);
int		coder_debug(t_coder *coder);
int		coder_refactor(t_coder *coder);
int		coder_compile(t_coder *coder);
int		burnout_check(t_coder *coder);
int		init_monitor_thread(pthread_t **monitor_thread, t_coder **coders);
int		join_all_threads(t_coder **coders);
int		print_coder_action(t_coder *coder, enum e_coder_action action);
int		is_all_eaten_enough(t_coder **coders);
void	coder_take_dongles(t_coder *coder);
void	coder_release_dongles(t_coder *coder);
int		free_destroy(t_coder **coders);
t_time	get_time(t_time start_time);

#endif