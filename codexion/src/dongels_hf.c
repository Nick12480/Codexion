/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongels_hf.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mverzilo <mverzilo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/12 18:16:42 by mverzilo          #+#    #+#             */
/*   Updated: 2026/12/25 18:05:02 by mverzilo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/codexion.h"


void	smart_sleep(t_coder *coder, long long duration)
{
	long long	start;

	(void)coder;
	start = get_time();
	while (get_time() - start < duration)
		usleep(1000);
}
