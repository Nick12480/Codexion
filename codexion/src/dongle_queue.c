/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle_queue.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mverzilo <mverzilo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/25 15:14:05 by mverzilo          #+#    #+#             */
/*   Updated: 2026/12/25 18:06:35 by mverzilo         ###   ########.fr       */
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

static void	wait_for_turn(t_coder *coder, t_dongle *dongel)
{
	struct timespec	until;

	while (dongel->queue.items[0].coder_id != coder->id
		|| dongel->taken || get_time() < dongel->available_at)
	{
		if (dongel->queue.items[0].coder_id != coder->id || dongel->taken)
			pthread_cond_wait(&dongel->cond, &dongel->mutex);
		else
		{
			until.tv_sec = dongel->available_at / 1000;
			until.tv_nsec = (dongel->available_at % 1000) * 1000000;
			pthread_cond_timedwait(&dongel->cond, &dongel->mutex, &until);
		}
	}
}

void	acquire_dongle(t_coder *coder, int index)
{
	t_dongle	*dongle;
	t_request	request;

	dongle = &coder->sim->dongles[index];
	pthread_mutex_lock(&dongle->mutex);
	request.key = make_key(coder, dongle);
	request.coder_id = coder->id;
	heap_push(&dongle->queue, request);
	wait_for_turn(coder, dongle);
	heap_pop(&dongle->queue);
	dongle->taken = 1;
	pthread_mutex_unlock(&dongle->mutex);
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
