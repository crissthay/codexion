/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tmontezu <tmontezu@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 18:13:30 by tmontezu          #+#    #+#             */
/*   Updated: 2026/11/21 14:56:10 by tmontezu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codex.h"

int	is_stopped(t_config *config)
{
    int is_stopped;

    pthread_mutex_lock(&config->state_mutex);
    is_stopped = config->stop;
    pthread_mutex_unlock(&config->state_mutex);
    return (is_stopped);
}

int	init_dongles(t_config *config)
{
    config->dongles = malloc(sizeof(t_dongle) * config->number_of_coders);
    if (!config->dongles)
	    return (0);
    int i;
    i = 0;
    while (i < config->number_of_coders)
    {
        pthread_mutex_init(&config->dongles[i].mutex, NULL);
		pthread_cond_init(&config->dongles[i].cond, NULL);
		config->dongles[i].seq = 0;
		config->dongles[i].queue.size = 0;
        config->dongles[i].taken = 0;
        config->dongles[i].available_at = 0;
        i++;
    }
    return (1);
}

static void	*lonely_coder(t_coder *coder)
{
	print_log(coder, "has taken a dongle");
	while (!is_stopped(coder->config))
		usleep(500);
	return (NULL);
}

static void	do_compile(t_coder *coder)
{
	pthread_mutex_lock(&coder->config->state_mutex);
	coder->last_compile = get_time_ms();
	pthread_mutex_unlock(&coder->config->state_mutex);
	print_log(coder, "is compiling");
	ms_sleep(coder->config->time_to_compile);
	pthread_mutex_lock(&coder->config->state_mutex);
	coder->compiles++;
	pthread_mutex_unlock(&coder->config->state_mutex);
	put_dongles(coder);
}

void	*coder_routine(void *arg)
{
	t_coder	*coder;

	coder = (t_coder *)arg;
	if (coder->config->number_of_coders == 1)
		return (lonely_coder(coder));
	while (!is_stopped(coder->config))
	{
		if (!take_dongles(coder))
			break ;
		do_compile(coder);
		print_log(coder, "is debugging");
		ms_sleep(coder->config->time_to_debug);
		print_log(coder, "is refactoring");
		ms_sleep(coder->config->time_to_refactor);
	}
	return (NULL);
}