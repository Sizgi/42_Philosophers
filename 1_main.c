/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   1_main.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sizgi <sizgi@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/11 13:53:35 by sizgi             #+#    #+#             */
/*   Updated: 2025/08/31 16:13:34 by sizgi            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

static int	init_data(char **args, t_philosophers *p_list, t_forks *f_list)
{
	int	i;

	get_data()->total_p = philo_atoi(args[0]);
	get_data()->time_to_survive = philo_atoi(args[1]);
	get_data()->time_to_eat = philo_atoi(args[2]);
	get_data()->time_to_sleep = philo_atoi(args[3]);
	get_data()->f_list = f_list;
	get_data()->p_list = p_list;
	get_data()->round = 0;
	if (args[4])
		get_data()->max_meals = philo_atoi(args[4]);
	else
		get_data()->max_meals = 0;
	get_data()->a_philo_died = 0;
	get_data()->all_fed = 0;
	i = 0;
	while (i < get_data()->total_p)
	{
		memset(&get_data()->p_list[i], 0, sizeof(t_philosophers));
		memset(&get_data()->p_list[i], 0, sizeof(t_forks));
		i++;
	}
	return (1);
}

static int	creator_of_the_philosophers(char **args)
{
	static t_philosophers	p_list[210];
	static t_forks			f_list[210];

	init_data(args, p_list, f_list);
	if (mutex_creator())
	{
		printf("a problem accured while initialising mutexes..\n");
		return (1);
	}
	if (philo_creator())
	{
		printf("a problem accured while creating threads..\n");
		return (1);
	}
	gods_supervision();
	clean_up();
	return (0);
}

static int	char_check(char **args)
{
	int	i;
	int	k;
	int	result;
	int	max;

	k = 0;
	max = 1000000;
	while (args[k])
	{
		i = 0;
		result = 0;
		while (args[k][i])
		{
			if (args[k][i] < '0' || args[k][i] > '9')
				return (-1);
			result = result * 10 + (args[k][i] - '0');
			if (result > max || result < 1)
				return (-1);
			i++;
		}
		if (i == 0)
			return (-1);
		k++;
	}
	return (0);
}

static int	argument_check(char **arguments, int argc)
{
	if (argc < 5 || argc > 6)
	{
		printf("Incorrect count of arguments: %d, need: 4-5\n", (argc - 1));
		return (1);
	}
	if (philo_atoi(arguments[0]) > 200)
	{
		printf("We cant handle that many Philosophers.. (acceptable 1-200)\n");
		return (1);
	}
	if (char_check(arguments) < 0)
	{
		printf("Only numerical characters and numbers \
between 0-1000000 are acceptable as arguments!\n");
		return (1);
	}
	return (0);
}

int	main(int argc, char **argv)
{
	if (argument_check(&argv[1], argc))
		return (1);
	if (creator_of_the_philosophers(&argv[1]))
		return (1);
	return (0);
}
