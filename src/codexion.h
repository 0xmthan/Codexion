/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtaheri@student.42istanbul.com.tr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/15 15:49:40 by mtaheri           #+#    #+#             */
/*   Updated: 2026/08/01 15:52:30 by mtaheri          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <string.h>
# include <stdio.h>
# include <limits.h>
# include <pthread.h>
# include <stdlib.h>
# include <unistd.h>
# include <time.h>

typedef long long		t_time;
typedef struct s_coder	t_coder;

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

typedef struct s_request
{
	t_coder		*coder;
	t_time		deadline;
	long long	seq;
}	t_request;

typedef struct s_pqueue
{
	t_request	*items;
	int			size;
	int			capacity;
}	t_pqueue;

typedef struct s_usb
{
	int				usb_id;
	pthread_mutex_t	lock;
	int				held;
	long long		next_seq;
	t_time			available_at;
	t_pqueue		queue;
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

struct s_coder
{
	int				coder_id;
	int				compile_count;
	t_usb			*left_usb;
	t_usb			*right_usb;
	t_arg			*args;
	t_time			last_compile;
	pthread_mutex_t	compile_mutex;
	pthread_t		thread;
};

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
int		coder_take_dongles(t_coder *coder);
void	coder_release_dongles(t_coder *coder);
int		free_destroy(t_coder **coders);
int		free_usb_list(t_usb *usb_list, int count);
void	pqueue_push(t_pqueue *pq, t_request req, enum e_scheduler s);
void	pqueue_pop(t_pqueue *pq, enum e_scheduler s);
int		usb_take_pair(t_usb *first, t_usb *second, t_coder *coder);
void	usb_release(t_usb *usb, t_coder *coder);
t_time	get_time(t_time start_time);
int		ft_wait(t_coder *coder, int duration_ms);

#endif