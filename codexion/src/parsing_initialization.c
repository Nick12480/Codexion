/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_initialization.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mverzilo <mverzilo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/09 20:30:56 by mverzilo          #+#    #+#             */
/*   Updated: 2026/12/28 14:58:00 by mverzilo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/codexion.h"
#include <limits.h>

static int	parse_int(const char *str, int *out)
{
	long long	value;
	int			i;

	value = 0;
	i = 0;
	if (str[0] == '\0')
		return (0);
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return (0);
		value = value * 10 + (str[i] - '0');
		if (value > INT_MAX)
			return (0);
		i++;
	}
	*out = (int)value;
	return (1);
}

int	parse_args(int ac, char **av, t_sim *sim)
{
	if (ac != 9)
		return (0);
	if (!parse_int(av[1], &sim->number_of_coders)
		|| !parse_int(av[2], &sim->time_to_burnout)
		|| !parse_int(av[3], &sim->time_to_compile)
		|| !parse_int(av[4], &sim->time_to_debug)
		|| !parse_int(av[5], &sim->time_to_refactor)
		|| !parse_int(av[6], &sim->number_of_compiles_required)
		|| !parse_int(av[7], &sim->dongle_cooldown))
		return (0);
	if (sim->number_of_coders < 1)
		return (0);
	if (strcmp(av[8], "fifo") && strcmp(av[8], "edf"))
		return (0);
	sim->scheduler = av[8];
	return (1);
}

int	p_i(int ac, char **av, t_sim *sim)
{
	if (!parse_args(ac, av, sim))
	{
		fprintf(stderr, "Error: invalid arguments\n");
		return (0);
	}
	sim->sim_over = 0;
	if (pthread_mutex_init(&sim->state_mutex, NULL) != 0)
	{
		printf("State mutex initialization failed\n");
		return (0);
	}
	if (!init_dongles(sim))
	{
		printf("Dongle initialization failed\n");
		return (0);
	}
	if (!init_coders(sim))
	{
		printf("Coder initialization failed\n");
		return (0);
	}
	return (1);
}
