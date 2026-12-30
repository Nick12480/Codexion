/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hf_gen.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mverzilo <mverzilo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/08 22:51:43 by mverzilo          #+#    #+#             */
/*   Updated: 2026/12/28 14:40:57 by mverzilo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/codexion.h"

int	ft_isdigit(int c)
{
	if (!('0' <= c && c <= '9'))
		return (0);
	return (1);
}

long long	get_time(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return ((tv.tv_sec * 1000LL) + (tv.tv_usec / 1000));
}

void	prinf_s(t_coder *coder, char *message)
{
	pthread_mutex_lock(&coder->sim->state_mutex);
	if (!coder->sim->sim_over)
		printf("%lld %d %s\n", get_time() - coder->sim->start_time,
			coder->id, message);
	pthread_mutex_unlock(&coder->sim->state_mutex);
}
