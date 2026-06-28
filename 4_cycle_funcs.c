/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   4_cycle_funcs.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sizgi <sizgi@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/24 14:39:47 by sizgi             #+#    #+#             */
/*   Updated: 2025/08/31 15:31:45 by sizgi            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

static int	thinking_func(t_philosophers *philo)
{
	int	round;

	pthread_mutex_lock(&get_data()->round_mutex);
	round = get_data()->round;
	pthread_mutex_unlock(&get_data()->round_mutex);
	if (deadorfed_check() != 0)
		return (1);
	if (can_eat_this_round(philo->p_index, round, get_data()->total_p) == 1)
		return (0);
	if (take_forks(philo, get_data()->f_list))
		return (1);
	philo->state = EATING;
	if (get_data()->total_p == 1)
		return (0);
	pthread_mutex_lock(&philo->p_mute);
	philo->time = get_time_func();
	philo->last_meal_time = get_time_func();
	philo->meals++;
	pthread_mutex_unlock(&philo->p_mute);
	if (print_it(philo, "is eating"))
		return (1);
	return (0);
}

static int	eating_func(t_philosophers *philo)
{
	if (deadorfed_check() != 0)
	{
		release_forks(philo, get_data()->f_list);
		return (1);
	}
	if (get_data()->total_p == 1)
		return (0);
	if (get_time_func() - philo->time >= get_data()->time_to_eat)
	{
		pthread_mutex_lock(&get_data()->round_mutex);
		if (philo->p_index == get_data()->round % get_data()->total_p)
			get_data()->round++;
		pthread_mutex_unlock(&get_data()->round_mutex);
		release_forks(philo, get_data()->f_list);
		philo->state = SLEEPING;
		pthread_mutex_lock(&philo->p_mute);
		philo->time = get_time_func();
		pthread_mutex_unlock(&philo->p_mute);
		if (print_it(philo, "is sleeping"))
			return (1);
	}
	return (0);
}

static int	sleeping_func(t_philosophers *philo)
{
	if (deadorfed_check() != 0)
		return (1);
	if (get_time_func() - philo->time >= get_data()->time_to_sleep)
	{
		philo->state = THINKING;
		pthread_mutex_lock(&philo->p_mute);
		philo->time = get_time_func();
		pthread_mutex_unlock(&philo->p_mute);
		if (print_it(philo, "is thinking"))
			return (1);
	}
	return (0);
}

static int	philo_sync(t_philosophers *philo)
{
	while (get_time_func() < get_time_values()->start)
		usleep(100);
	if (philo->state == HANDICAPPED)
	{
		usleep(200);
		philo->state = THINKING;
	}
	pthread_mutex_lock(&get_data()->gods_mutex);
	if (get_data()->a_philo_died)
	{
		pthread_mutex_unlock(&get_data()->gods_mutex);
		return (1);
	}
	pthread_mutex_unlock(&get_data()->gods_mutex);
	return (0);
}

void	*thread_function_1(t_philosophers *philo)
{
	if (philo_sync(philo))
		return (NULL);
	while (1)
	{
		if (philo->state == THINKING)
		{
			if (thinking_func(philo))
				break ;
		}
		else if (philo->state == EATING)
		{
			if (eating_func(philo))
				break ;
		}
		else if (philo->state == SLEEPING)
		{
			if (sleeping_func(philo))
				break ;
		}
		usleep(200);
	}
	return (NULL);
}
