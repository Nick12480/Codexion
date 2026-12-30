/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mverzilo <mverzilo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 12:34:37 by mverzilo          #+#    #+#             */
/*   Updated: 2026/12/29 16:12:59 by mverzilo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/codexion.h"

int	is_over(t_sim *sim)
{
	int	over;

	pthread_mutex_lock(&sim->state_mutex);
	over = sim->sim_over;
	pthread_mutex_unlock(&sim->state_mutex);
	return (over);
}

void	set_over(t_sim *sim)
{
	pthread_mutex_lock(&sim->state_mutex);
	sim->sim_over = 1;
	pthread_mutex_unlock(&sim->state_mutex);
}

static int	check_coder(t_coder *coder)
{
	t_sim		*sim;
	long long	now;
	int			done;

	sim = coder->sim;
	pthread_mutex_lock(&sim->state_mutex);
	now = get_time();
	done = coder->compiles_done >= sim->number_of_compiles_required;
	if (!done && !sim->sim_over
		&& now - coder->last_action >= sim->time_to_burnout)
	{
		sim->sim_over = 1;
		printf("%lld %d burned out\n", now - sim->start_time, coder->id);
	}
	pthread_mutex_unlock(&sim->state_mutex);
	return (done);
}

void	*monitor_routine(void *arg)
{
	t_sim	*sim;
	int		i;
	int		finished;

	sim = (t_sim *)arg;
	while (!is_over(sim))
	{
		i = 0;
		finished = 0;
		while (i < sim->number_of_coders)
		{
			finished += check_coder(&sim->coders[i]);
			i++;
		}
		if (finished == sim->number_of_coders)
			set_over(sim);
		usleep(1000);
	}
	wake_all(sim);
	return (NULL);
}
