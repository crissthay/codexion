/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   filo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tmontezu <tmontezu@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/21 14:55:59 by tmontezu          #+#    #+#             */
/*   Updated: 2026/12/15 15:27:48 by tmontezu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codex.h"

static long	request_key(t_coder *coder)
{
	long	key;

	pthread_mutex_lock(&coder->config->state_mutex);
	if (coder->config->scheduler == 0)
	{
		key = coder->config->ticket;
		coder->config->ticket++;
	}
	else
		key = coder->last_compile + coder->config->time_to_burnout;
	pthread_mutex_unlock(&coder->config->state_mutex);
	return (key);
}

static int	can_take(t_coder *coder, t_dongle *dongle)
{
	return (dongle->queue.items[0].id == coder->id && !dongle->taken
		&& get_time_ms() >= dongle->available_at);
}

void	enqueue(t_coder *coder, t_dongle *lo, t_dongle *hi)
{
	long	key;

	key = request_key(coder);
	heap_push(&lo->queue, key, coder->id);
	pthread_mutex_lock(&hi->mutex);
	heap_push(&hi->queue, key, coder->id);
	pthread_mutex_unlock(&hi->mutex);
}

int	try_take(t_coder *coder, t_dongle *lo, t_dongle *hi)
{
	int	ok;

	pthread_mutex_lock(&hi->mutex);
	ok = can_take(coder, lo) && can_take(coder, hi);
	if (ok)
	{
		heap_pop(&lo->queue);
		heap_pop(&hi->queue);
		lo->taken = 1;
		hi->taken = 1;
	}
	pthread_mutex_unlock(&hi->mutex);
	return (ok);
}

void	wait_a_bit(t_dongle *dongle)
{
	struct timespec	ts;
	long			ms;

	ms = get_time_ms() + 1;
	ts.tv_sec = ms / 1000;
	ts.tv_nsec = (ms % 1000) * 1000000;
	pthread_cond_timedwait(&dongle->cond, &dongle->mutex, &ts);
}