/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongels.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mverzilo <mverzilo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/12 17:33:59 by mverzilo          #+#    #+#             */
/*   Updated: 2026/12/25 17:57:28 by mverzilo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/codexion.h"

void	take_dongles(t_coder *coder)
{
	int	first;
	int	second;

	first = coder->id - 1;
	second = coder->id % coder->sim->number_of_coders;
	if (first > second)
	{
		first = second;
		second = coder->id - 1;
	}
	acquire_dongle(coder, first);
	prinf_s(coder, "has taken a dongle");
	acquire_dongle(coder, second);
	prinf_s(coder, "has taken a dongle");
}

void	release_dongles(t_coder *coder)
{
	drop_dongle(coder, coder->id - 1);
	drop_dongle(coder, coder->id % coder->sim->number_of_coders);
}
