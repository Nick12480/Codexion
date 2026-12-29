/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mverzilo <mverzilo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/08 22:23:53 by mverzilo          #+#    #+#             */
/*   Updated: 2026/12/28 14:46:49 by mverzilo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/codexion.h"

int	main(int ac, char **av)
{
	t_sim		sim;
	pthread_t	*threads;
    pthread_t   monitor;

	if (!(p_i(ac, av, &sim)))
		return (1);
	threads = malloc(sizeof(pthread_t) * sim.number_of_coders);
	if (!threads)
		return (1);
	sim.start_time = get_time();
	if (!init_threads(&sim, threads))
		return (1);
	if (pthread_create(&monitor, NULL, monitor_routine, &sim) != 0)
		return (1);
	pthread_join(monitor, NULL);
	if (!wait_threads(&sim, threads))
		return (1);
	return (0);
	
}
