/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tmontezu <tmontezu@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 18:12:25 by tmontezu          #+#    #+#             */
/*   Updated: 2026/12/16 18:21:25 by tmontezu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEX_H
# define CODEX_H

# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/time.h>
# include <time.h>
# include <unistd.h>

typedef struct s_req
{
	long			key;
	int				id;
}					t_req;

typedef struct s_heap
{
	t_req			items[2];
	int				size;
}					t_heap;

typedef struct s_dongle
{
	pthread_mutex_t	mutex;
	pthread_cond_t	cond;
	int				taken;
	long			available_at;
	long			seq;
	t_heap			queue;
}					t_dongle;

typedef struct s_config
{
	int				number_of_coders;
	int				time_to_burnout;
	int				time_to_compile;
	int				time_to_debug;
	int				time_to_refactor;
	int				number_of_compiles_required;
	int				dongle_cooldown;
	int				scheduler;
	long			ticket;
	pthread_mutex_t	log_mutex;
	pthread_mutex_t	state_mutex;
	int				stop;
	t_dongle		*dongles;
	long			start_time;
}					t_config;

typedef struct s_coder
{
	int				id;
	int				compiles;
	long			last_compile;
	pthread_t		thread;
	t_config		*config;
	t_dongle		*left;
	t_dongle		*right;
}					t_coder;

// int
int					is_valid_number(char *str);
int					is_max(char *str);
int					init_dongles(t_config *config);
int					is_stopped(t_config *config);
int					take_dongles(t_coder *coder);
int					print_error(char *msg);
int					is_burned(t_coder *coder);
int					all_done(t_coder *coders, t_config *config);
int					try_take(t_coder *coder, t_dongle *lo, t_dongle *hi);
int					can_compile(t_coder *coder);


// long
long				get_time_ms(void);

// void
void				init_config(t_config *config, char **argv);
void				print_log(t_coder *coder, char *msg);
void				*coder_routine(void *arg);
void				ms_sleep(long ms);
void				put_dongles(t_coder *coder);
void				*monitor_routine(void *arg);
void				heap_push(t_heap *heap, long key, int id);
void				heap_pop(t_heap *heap);
void				put_dongles(t_coder *coder);
void				print_burnout(t_coder *coder);
void				cleanup(t_config *config, t_coder *coders);
void				set_stop(t_config *config);
void				wake_all(t_config *config);
void				enqueue(t_coder *coder, t_dongle *lo, t_dongle *hi);
void				wait_a_bit(t_dongle *dongle);



// t
t_coder				*init_coders(t_config *config);

#endif