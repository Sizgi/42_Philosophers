/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   6_god_funcs.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sizgi <sizgi@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/11 19:55:05 by sizgi             #+#    #+#             */
/*   Updated: 2025/08/31 14:49:01 by sizgi            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

static int	gods_message(int i, int code, char *text)
{
	pthread_mutex_lock(&get_data()->print_sync);
	if (code == 1)
		printf("%ld %d %s\n", get_time_between(), i, text);
	else if (code == 2)
		printf("%ld %s\n", get_time_between(), text);
	pthread_mutex_unlock(&get_data()->print_sync);
	return (0);
}

static int	check_if_painfully_died(void)
{
	int	i;

	i = 0;
	while (i < get_data()->total_p)
	{
		pthread_mutex_lock(&get_data()->p_list[i].p_mute);
		if (get_time_between_meal(get_data()->p_list[i].last_meal_time)
			> get_data()->time_to_survive)
		{
			pthread_mutex_unlock(&get_data()->p_list[i].p_mute);
			pthread_mutex_lock(&get_data()->gods_mutex);
			get_data()->a_philo_died = i + 1;
			pthread_mutex_unlock(&get_data()->gods_mutex);
			return (1);
		}
		pthread_mutex_unlock(&get_data()->p_list[i].p_mute);
		i++;
	}
	return (0);
}

static int	check_if_all_fed(void)
{
	int	i;

	i = 0;
	while (i < get_data()->total_p)
	{
		pthread_mutex_lock(&get_data()->p_list[i].p_mute);
		if (get_data()->p_list[i].meals < get_data()->max_meals)
		{
			pthread_mutex_unlock(&get_data()->p_list[i].p_mute);
			return (0);
		}
		pthread_mutex_unlock(&get_data()->p_list[i].p_mute);
		i++;
	}
	pthread_mutex_lock(&get_data()->gods_mutex);
	get_data()->all_fed = 1;
	pthread_mutex_unlock(&get_data()->gods_mutex);
	return (1);
}

int	gods_supervision(void)
{
	while (1)
	{
		if (check_if_painfully_died())
		{
			gods_message(get_data()->a_philo_died, 1, "died, we all \
knew this game is dangerous, but this.. this is too much!");
			return (0);
		}
		if (get_data()->max_meals > 0 && check_if_all_fed())
		{
			gods_message(get_data()->total_p, 2, "all fed folks, \
its time for cleaning..");
			return (0);
		}
		usleep(100);
	}
	return (0);
}
