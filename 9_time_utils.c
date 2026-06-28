/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sizgi <sizgi@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/31 13:47:57 by sizgi             #+#    #+#             */
/*   Updated: 2025/08/28 20:32:09 by sizgi            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

long	get_time_func(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return ((tv.tv_sec * 1000) + (tv.tv_usec / 1000));
}

long	get_time_between(void)
{
	return (get_time_func() - get_time_values()->start);
}

long	get_time_between_meal(long last_meal_time)
{
	return (get_time_func() - last_meal_time);
}

void	set_start(long start)
{
	get_time_values()->start = start;
}

t_time	*get_time_values(void)
{
	static t_time	time_values;

	return (&time_values);
}
