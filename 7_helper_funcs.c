/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   7_helper_funcs.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sizgi <sizgi@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/25 15:20:14 by sizgi             #+#    #+#             */
/*   Updated: 2025/08/31 14:45:40 by sizgi            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

int	can_eat_this_round(int i, int round, int total_p)
{
	int	k;
	int	j;
	int	pick;
	int	start;

	start = round % total_p;
	if (total_p % 2 == 0)
		return (0);
	k = (total_p - 1) / 2;
	j = 0;
	while (j < k)
	{
		pick = (start + 2 * j) % total_p;
		if (pick == i)
			return (0);
		j++;
	}
	return (1);
}

void	a_philo_who_cant_eat_with_one_fork(t_philosophers *philo,
		t_forks *f_list, int code)
{
	if (code == 1)
	{
		pthread_mutex_lock(&(f_list[philo->r_fork].fork));
		if (print_it(philo, "took the fork"))
			release_forks(philo, f_list);
	}
	else
		pthread_mutex_unlock(&(f_list[philo->r_fork].fork));
}

int	deadorfed_check(void)
{
	pthread_mutex_lock(&get_data()->gods_mutex);
	if (get_data()->a_philo_died > 0 || get_data()->all_fed > 0)
	{
		pthread_mutex_unlock(&get_data()->gods_mutex);
		return (1);
	}
	pthread_mutex_unlock(&get_data()->gods_mutex);
	return (0);
}

int	print_it(t_philosophers *philo, char *text)
{
	pthread_mutex_lock(&get_data()->print_sync);
	if (deadorfed_check() != 0)
	{
		if (philo->state == EATING)
			release_forks(philo, get_data()->f_list);
		pthread_mutex_unlock(&get_data()->print_sync);
		return (1);
	}
	printf("%ld %d %s\n", get_time_between(), philo->p_index + 1, text);
	pthread_mutex_unlock(&get_data()->print_sync);
	return (0);
}

long	philo_atoi(char *arg)
{
	long	i;
	long	r;

	i = 0;
	r = 0;
	while (arg[i] >= '0' && arg[i] <= '9')
	{
		r = r * 10 + (arg[i] - '0');
		i++;
	}
	return (r);
}
