/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   filo2.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tmontezu <tmontezu@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 17:29:21 by tmontezu          #+#    #+#             */
/*   Updated: 2026/12/16 18:20:54 by tmontezu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codex.h"

static void	order_dongles(t_coder *coder, t_dongle **lo, t_dongle **hi)
{
	*lo = coder->left;
	*hi = coder->right;
	if (*lo > *hi)
	{
		*lo = coder->right;
		*hi = coder->left;
	}
}

int	take_dongles(t_coder *coder)
{
	t_dongle	*lo;
	t_dongle	*hi;
	int			got;

	order_dongles(coder, &lo, &hi);
	pthread_mutex_lock(&lo->mutex);
	enqueue(coder, lo, hi);
	got = 0;
	while (!got && !is_stopped(coder->config))
	{
		got = try_take(coder, lo, hi);
		if (!got)
			wait_a_bit(lo);
	}
	pthread_mutex_unlock(&lo->mutex);
	if (!got)
		return (0);
	print_log(coder, "has taken a dongle");
	print_log(coder, "has taken a dongle");
	return (1);
}

static void	put_one(t_dongle *dongle, long cooldown)
{
	pthread_mutex_lock(&dongle->mutex);
	dongle->taken = 0;
	dongle->available_at = get_time_ms() + cooldown;
	pthread_cond_broadcast(&dongle->cond);
	pthread_mutex_unlock(&dongle->mutex);
}

void	put_dongles(t_coder *coder)
{
	put_one(coder->left, coder->config->dongle_cooldown);
	put_one(coder->right, coder->config->dongle_cooldown);
}

///funcao axiliar

int	can_compile(t_coder *coder)
{
	int	compiles;

	pthread_mutex_lock(&coder->config->state_mutex);
	compiles = (coder->compiles
			< coder->config->number_of_compiles_required);
	pthread_mutex_unlock(&coder->config->state_mutex);
	return (compiles && !is_stopped(coder->config));
}