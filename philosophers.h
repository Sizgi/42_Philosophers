/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosophers.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sizgi <sizgi@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/06 16:22:19 by sizgi             #+#    #+#             */
/*   Updated: 2025/08/31 15:55:59 by sizgi            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILOSOPHERS_H
# define PHILOSOPHERS_H

# include <pthread.h>
# include <stdio.h>
# include <string.h>
# include <sys/time.h>
# include <unistd.h>

typedef enum e_state
{
	EATING,
	SLEEPING,
	THINKING,
	HANDICAPPED,
}					t_state;

typedef struct s_philosophers
{
	pthread_t		thread;
	pthread_mutex_t	p_mute;
	t_state			state;
	int				p_index;
	int				meals;
	int				r_fork;
	int				l_fork;
	long			time;
	long			last_meal_time;
}					t_philosophers;

typedef struct s_forks
{
	pthread_mutex_t	fork;
	int				f_index;
	int				total_forks;
}					t_forks;

typedef struct s_data
{
	t_philosophers	*p_list;
	t_forks			*f_list;
	long			time_to_eat;
	long			time_to_sleep;
	long			time_to_survive;
	int				total_p;
	int				max_meals;
	int				a_philo_died;
	int				all_fed;
	int				round;
	pthread_mutex_t	gods_mutex;
	pthread_mutex_t	print_sync;
	pthread_mutex_t	round_mutex;
}					t_data;

typedef struct s_time
{
	long			start;
	long			between;
	long			between_meals;
}					t_time;

void				clean_up(void);
t_data				*get_data(void);
int					philo_creator(void);
long				philo_atoi(char *arg);
int					mutex_creator(void);
void				set_start(long start);
long				get_time_between_meal(long last_meal_time);
int					print_it(t_philosophers *philo, char *text);
int					deadorfed_check(void);
int					take_forks(t_philosophers *philo, t_forks *f_list);
void				release_forks(t_philosophers *philo, t_forks *f_list);
long				get_time_between(void);
void				mutex_killer(int i, int code);
int					gods_supervision(void);
t_time				*get_time_values(void);
long				get_time_func(void);
void				*thread_function_1(t_philosophers *philo);
void				a_philo_who_cant_eat_with_one_fork(t_philosophers *philo,
						t_forks *f_list, int code);
int					can_eat_this_round(int i, int round, int total_p);

#endif
