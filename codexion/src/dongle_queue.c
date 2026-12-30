/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle_queue.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mverzilo <mverzilo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/25 15:14:05 by mverzilo          #+#    #+#             */
/*   Updated: 2026/12/30 13:26:33 by mverzilo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/codexion.h"

static long long	make_key(t_coder *coder, t_dongle *dongel)
{
	if (!strcmp(coder->sim->scheduler, "edf"))
		return (coder->last_action + coder->sim->time_to_burnout);
	dongel->ticket++;
	return (dongel->ticket);
}

static void	wait_for_turn(t_coder *coder, t_dongle *dongle)
{
	struct timespec	until;

	while (!is_over(coder->sim)
		&& (dongle->queue.items[0].coder_id != coder->id
			|| dongle->taken || get_time() < dongle->available_at))
	{
		if (dongle->queue.items[0].coder_id != coder->id || dongle->taken)
			pthread_cond_wait(&dongle->cond, &dongle->mutex);
		else
		{
			until.tv_sec = dongle->available_at / 1000;
			until.tv_nsec = (dongle->available_at % 1000) * 1000000;
			pthread_cond_timedwait(&dongle->cond, &dongle->mutex, &until);
		}
	}
}

int	acquire_dongle(t_coder *coder, int index)
{
	t_dongle	*dongle;
	t_request	request;

	dongle = &coder->sim->dongles[index];
	pthread_mutex_lock(&dongle->mutex);
	request.key = make_key(coder, dongle);
	request.coder_id = coder->id;
	heap_push(&dongle->queue, request);
	wait_for_turn(coder, dongle);
	if (is_over(coder->sim))
	{
		pthread_mutex_unlock(&dongle->mutex);
		return (0);
	}
	heap_pop(&dongle->queue);
	dongle->taken = 1;
	pthread_mutex_unlock(&dongle->mutex);
	return (1);
}

void	drop_dongle(t_coder *coder, int index)
{
	t_dongle	*dongle;

	dongle = &coder->sim->dongles[index];
	pthread_mutex_lock(&dongle->mutex);
	dongle->taken = 0;
	dongle->available_at = get_time() + coder->sim->dongle_cooldown;
	pthread_cond_broadcast(&dongle->cond);
	pthread_mutex_unlock(&dongle->mutex);
}

void	wake_all(t_sim *sim)
{
	int	i;

	i = 0;
	while (i < sim->number_of_coders)
	{
		pthread_mutex_lock(&sim->dongles[i].mutex);
		pthread_cond_broadcast(&sim->dongles[i].cond);
		pthread_mutex_unlock(&sim->dongles[i].mutex);
		i++;
	}
}
