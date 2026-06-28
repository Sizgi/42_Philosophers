/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   2_mutex_funcs.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sizgi <sizgi@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/28 16:25:49 by sizgi             #+#    #+#             */
/*   Updated: 2025/08/31 14:53:34 by sizgi            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

static int	fork_mutex_creator(void)
{
	int	i;

	i = 0;
	while (i < get_data()->total_p)
	{
		get_data()->f_list[i].f_index = i;
		get_data()->f_list[i].total_forks = get_data()->total_p;
		if (pthread_mutex_init(&get_data()->f_list[i].fork, NULL) != 0)
		{
			mutex_killer(i, 1);
			return (1);
		}
		i++;
	}
	return (0);
}

static int	philo_mutex_creator(void)
{
	int	i;

	i = 0;
	while (i < get_data()->total_p)
	{
		if (pthread_mutex_init(&(get_data()->p_list[i].p_mute), NULL))
		{
			mutex_killer(i, 2);
			return (1);
		}
		i++;
	}
	return (0);
}

static int	god_mutex_creator(void)
{
	if (pthread_mutex_init(&get_data()->gods_mutex, NULL))
	{
		mutex_killer(get_data()->total_p, 3);
		return (1);
	}
	if (pthread_mutex_init(&get_data()->print_sync, NULL))
	{
		mutex_killer(get_data()->total_p, 4);
		return (1);
	}
	if (pthread_mutex_init(&get_data()->round_mutex, NULL))
	{
		mutex_killer(get_data()->total_p, 5);
		return (1);
	}
	return (0);
}

void	mutex_killer(int i, int code)
{
	int	count;

	count = 0;
	if (code == 1)
	{
		while (count < i)
			pthread_mutex_destroy(&get_data()->f_list[count++].fork);
	}
	else if (code == 2 || code == 3)
	{
		mutex_killer(get_data()->total_p, 1);
		while (count < i)
			pthread_mutex_destroy(&get_data()->p_list[count++].p_mute);
	}
	else if (code == 4)
	{
		mutex_killer(get_data()->total_p, 2);
		pthread_mutex_destroy(&get_data()->gods_mutex);
	}
	else if (code == 5)
	{
		mutex_killer(get_data()->total_p, 2);
		pthread_mutex_destroy(&get_data()->gods_mutex);
		pthread_mutex_destroy(&get_data()->print_sync);
	}
}

int	mutex_creator(void)
{
	if (fork_mutex_creator())
		return (1);
	if (philo_mutex_creator())
		return (1);
	if (god_mutex_creator())
		return (1);
	return (0);
}
