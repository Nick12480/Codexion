/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongels.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mverzilo <mverzilo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/12 17:33:59 by mverzilo          #+#    #+#             */
/*   Updated: 2026/12/30 13:24:00 by mverzilo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/codexion.h"

int	take_dongles(t_coder *coder)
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
	if (!acquire_dongle(coder, first))
		return (0);
	prinf_s(coder, "has taken a dongle");
	if (!acquire_dongle(coder, second))
	{
		drop_dongle(coder, first);
		return (0);
	}
	prinf_s(coder, "has taken a dongle");
	return (1);
}

void	release_dongles(t_coder *coder)
{
	drop_dongle(coder, coder->id - 1);
	drop_dongle(coder, coder->id % coder->sim->number_of_coders);
}
