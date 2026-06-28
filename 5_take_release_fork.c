/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   5_take_release_fork.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sizgi <sizgi@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 15:24:03 by sizgi             #+#    #+#             */
/*   Updated: 2025/08/31 16:10:22 by sizgi            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

static void	release_one_fork(t_philosophers *philo, t_forks *f_list)
{
	if (philo->p_index % 2 == 0)
		pthread_mutex_unlock(&(f_list[philo->r_fork].fork));
	else
		pthread_mutex_unlock(&(f_list[philo->l_fork].fork));
}

static int	print_check(t_philosophers *philo, t_forks *f_list, int code)
{
	if (code == 1)
	{
		if (print_it(philo, "has taken a fork"))
		{
			release_one_fork(philo, f_list);
			return (1);
		}
	}
	else
	{
		if (print_it(philo, "has taken a fork"))
		{
			release_forks(philo, f_list);
			return (1);
		}
	}
	return (0);
}

int	take_forks(t_philosophers *philo, t_forks *f_list)
{
	if (deadorfed_check() != 0)
		return (1);
	if (get_data()->total_p == 1)
	{
		a_philo_who_cant_eat_with_one_fork(philo, f_list, 1);
		return (0);
	}
	if (philo->p_index % 2 == 0)
	{
		pthread_mutex_lock(&(f_list[philo->r_fork].fork));
		if (print_check(philo, f_list, 1))
			return (1);
		pthread_mutex_lock(&(f_list[philo->l_fork].fork));
	}
	else
	{
		pthread_mutex_lock(&(f_list[philo->l_fork].fork));
		if (print_check(philo, f_list, 1))
			return (1);
		pthread_mutex_lock(&(f_list[philo->r_fork].fork));
	}
	if (print_check(philo, f_list, 2))
		return (1);
	return (0);
}

void	release_forks(t_philosophers *philo, t_forks *f_list)
{
	if (get_data()->total_p == 1)
	{
		a_philo_who_cant_eat_with_one_fork(philo, f_list, 2);
	}
	else if (philo->p_index % 2 == 0)
	{
		pthread_mutex_unlock(&(f_list[philo->l_fork].fork));
		pthread_mutex_unlock(&(f_list[philo->r_fork].fork));
	}
	else
	{
		pthread_mutex_unlock(&(f_list[philo->r_fork].fork));
		pthread_mutex_unlock(&(f_list[philo->l_fork].fork));
	}
}
