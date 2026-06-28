/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   8_get_funcs.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sizgi <sizgi@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/25 15:22:16 by sizgi             #+#    #+#             */
/*   Updated: 2025/08/31 14:53:23 by sizgi            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

t_data	*get_data(void)
{
	static t_data	info;

	return (&info);
}

void	clean_up(void)
{
	int	i;

	i = 0;
	while (i < get_data()->total_p)
	{
		pthread_join(get_data()->p_list[i].thread, NULL);
		i++;
		usleep(10);
	}
	mutex_killer(get_data()->total_p, 5);
	pthread_mutex_destroy(&get_data()->round_mutex);
}
