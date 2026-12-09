/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   filo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tmontezu <tmontezu@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/21 14:55:59 by tmontezu          #+#    #+#             */
/*   Updated: 2026/11/21 14:56:00 by tmontezu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codex.h"

static long	request_key(t_coder *coder, t_dongle *dongle)
{
	long	key;

	if (coder->config->scheduler == 0)
		return (dongle->seq++);
	pthread_mutex_lock(&coder->config->state_mutex);
	key = coder->last_compile + coder->config->time_to_burnout;
	pthread_mutex_unlock(&coder->config->state_mutex);
	return (key);
}

static int	can_take(t_coder *coder, t_dongle *dongle)
{
	return (dongle->queue.items[0].id == coder->id
		&& !dongle->taken && get_time_ms() >= dongle->available_at);
}

static void	wait_dongle(t_coder *coder, t_dongle *dongle)
{
	struct timespec	ts;

	if (dongle->queue.items[0].id == coder->id && !dongle->taken)
	{
		ts.tv_sec = dongle->available_at / 1000;
		ts.tv_nsec = (dongle->available_at % 1000) * 1000000;
		pthread_cond_timedwait(&dongle->cond, &dongle->mutex, &ts);
	}
	else
		pthread_cond_wait(&dongle->cond, &dongle->mutex);
}

static int	take_one(t_coder *coder, t_dongle *dongle)
{
	pthread_mutex_lock(&dongle->mutex);
	heap_push(&dongle->queue, request_key(coder, dongle), coder->id);
	while (!is_stopped(coder->config) && !can_take(coder, dongle))
		wait_dongle(coder, dongle);
	if (is_stopped(coder->config))
	{
		pthread_mutex_unlock(&dongle->mutex);
		return (0);
	}
	heap_pop(&dongle->queue);
	dongle->taken = 1;
	pthread_mutex_unlock(&dongle->mutex);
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

int	take_dongles(t_coder *coder)
{
	t_dongle	*first;
	t_dongle	*second;

	first = coder->left;
	second = coder->right;
	if (coder->id % 2 == 0)
	{
		first = coder->right;
		second = coder->left;
	}
	if (!take_one(coder, first))
		return (0);
	print_log(coder, "has taken a dongle");
	if (!take_one(coder, second))
		return (0);
	print_log(coder, "has taken a dongle");
	return (1);
}

void	put_dongles(t_coder *coder)
{
	put_one(coder->left, coder->config->dongle_cooldown);
	put_one(coder->right, coder->config->dongle_cooldown);
}
