/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_hf.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mverzilo <mverzilo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/08 22:41:39 by mverzilo          #+#    #+#             */
/*   Updated: 2026/12/29 16:14:29 by mverzilo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/codexion.h"

static void	start_compile(t_coder *coder)
{
	pthread_mutex_lock(&coder->sim->state_mutex);
	coder->last_action = get_time();
	pthread_mutex_unlock(&coder->sim->state_mutex);
	prinf_s(coder, "is compiling");
}

static void	finish_compeile(t_coder *coder)
{
	pthread_mutex_lock(&coder->sim->state_mutex);
	coder->compiles_done++;
	pthread_mutex_unlock(&coder->sim->state_mutex);
}

void	*coder_routine(void *arg)
{
	t_coder	*coder;

	coder = (t_coder *)arg;
	while (!is_over(coder->sim)
		&& coder->compiles_done < coder->sim->number_of_compiles_required)
	{
		if (!take_dongles(coder))
			break ;
		start_compile(coder);
		smart_sleep(coder, coder->sim->time_to_compile);
		finish_compeile(coder);
		release_dongles(coder);
		prinf_s(coder, "is debugging");
		smart_sleep(coder, coder->sim->time_to_debug);
		prinf_s(coder, "is refactoring");
		smart_sleep(coder, coder->sim->time_to_refactor);
	}
	return (NULL);
}
