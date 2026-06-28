/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   3_philo_funcs.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sizgi <sizgi@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/25 15:23:57 by sizgi             #+#    #+#             */
/*   Updated: 2025/08/31 14:53:14 by sizgi            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

static void	*thread_function(void *philo)
{
	t_philosophers	*temp_philo;

	temp_philo = (t_philosophers *)philo;
	thread_function_1(temp_philo);
	return (NULL);
}

static void	philo_infos(int i)
{
	get_data()->p_list[i].p_index = i;
	get_data()->p_list[i].r_fork = i;
	get_data()->p_list[i].l_fork = (i + get_data()->total_p - 1)
	% get_data()->total_p;
	get_data()->p_list[i].meals = 0;
	if ((i + 1) % 2 == 0)
		get_data()->p_list[i].state = HANDICAPPED;
	else
		get_data()->p_list[i].state = THINKING;
	if (i == 0)
	{
		get_data()->p_list[i].time = get_time_func() + (get_data()->total_p
			* 10);
		get_data()->p_list[i].last_meal_time = get_time_func()
		+ (get_data()->total_p * 10);
		set_start(get_data()->p_list[i].time);
	}
	else
	{
		get_data()->p_list[i].time = get_time_values()->start;
		get_data()->p_list[i].last_meal_time = get_time_values()->start;
	}
}

static void	thread_killer(int i)
{
	int	count;

	count = 0;
	while (count < i)
	{
		pthread_join(get_data()->p_list[count++].thread, NULL);
		usleep(10);
	}
}

int	philo_creator(void)
{
	int	i;

	i = 0;
	while (i < get_data()->total_p)
	{
		philo_infos(i);
		if (pthread_create(&get_data()->p_list[i].thread, NULL, thread_function,
				(void *)&get_data()->p_list[i]))
		{
			pthread_mutex_lock(&get_data()->gods_mutex);
			get_data()->a_philo_died = 1;
			pthread_mutex_unlock(&get_data()->gods_mutex);
			thread_killer(i);
			mutex_killer(get_data()->total_p, 5);
			pthread_mutex_destroy(&get_data()->round_mutex);
			return (1);
		}
		i++;
		usleep(10);
	}
	return (0);
}
