/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mverzilo <mverzilo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/08 22:23:57 by mverzilo          #+#    #+#             */
/*   Updated: 2026/12/30 13:32:07 by mverzilo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

// pthread_*
#include <pthread.h>

// gettimeofday
#include <sys/time.h>

// clock_gettime
#include <time.h>

// usleep, write
#include <unistd.h>

// malloc, free, atoi
#include <stdlib.h>

// printf, fprintf
#include <stdio.h>

// strcmp, strlen, memset
#include <string.h>

#define THINKING 0
#define COMPILING 1
#define DEBUGGING 2
#define REFACTORING 3
#define DEAD 4

typedef struct s_request
{
	long long	key;
	int			coder_id;
}	t_request;


typedef struct s_heap
{
	t_request	items[2];
	int			size;
}	t_heap;

typedef struct s_dongle
{
	pthread_mutex_t	mutex;
	pthread_cond_t	cond;
	int				taken;
	long long		available_at;
	t_heap			queue;
	long long		ticket;
}	t_dongle;

typedef struct s_sim	t_sim;

typedef struct s_coder
{
	int			id;
	int			compiles_done;
	long long	last_action;
	long long	waiting_since;
	int			state;
	int			dead;
	t_sim		*sim;
}	t_coder;

typedef struct s_sim
{
	int				number_of_coders;
	int				time_to_burnout;
	int				time_to_compile;
	int				time_to_debug;
	int				time_to_refactor;
	int				number_of_compiles_required;
	int				dongle_cooldown;
	char			*scheduler;
	t_dongle		*dongles;
	t_coder			*coders;
	long long		start_time;
	pthread_mutex_t	state_mutex;
	pthread_mutex_t	scheduler_mutex;
	int				sim_over;
}	t_sim;

int			ft_isdigit(int c);

int			is_valide_to_scheduler(int ac, char **av);
int			valideit_the_scheduler(char **av);
int			convert_args(char **av, t_sim *sim);
int			init_dongles(t_sim *sim);
int			init_coders(t_sim *sim);
int			init_threads(t_sim *sim, pthread_t *threads);
int			wait_threads(t_sim *sim, pthread_t *threads);
long long	get_time(void);
void		*coder_routine(void *arg);
int			p_i(int ac, char **av, t_sim *sim);
void		smart_sleep(t_coder *coder, long long duration);
void		prinf_s(t_coder *coder, char *message);
void		heap_push(t_heap *heap, t_request request);
void		heap_pop(t_heap *heap);
int 		acquire_dongle(t_coder *coder, int index);
void		drop_dongle(t_coder *coder, int index);
int 		take_dongles(t_coder *coder);
void		release_dongles(t_coder *coder);
int			is_over(t_sim *sim);
void		str_over(t_sim *sim);
void		*monitor_routine(void *arg);
void		wake_all(t_sim *sim);

