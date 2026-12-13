/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tmontezu <tmontezu@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/21 14:56:13 by tmontezu          #+#    #+#             */
/*   Updated: 2026/11/21 14:57:35 by tmontezu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codex.h"

void	*monitor_routine(void *arg)
{
	t_coder		*coders;
	t_config	*config;
	int			i;

	coders = (t_coder *)arg;
	config = coders[0].config;
	while (1)
	{
		i = -1;
		while (++i < config->number_of_coders)
		{
			if (is_burned(&coders[i]))
			{
				print_burnout(&coders[i]);
				return (wake_all(config), NULL);
			}
		}
		if (all_done(coders, config))
		{
			set_stop(config);
			return (wake_all(config), NULL);
		}
		usleep(500);
	}
}

int	print_error(char *msg)
{
	if (write(2, msg, strlen(msg)) < 0)
		return (0);
	return (0);
}

void	cleanup(t_config *config, t_coder *coders)
{
	int	i;

	i = 0;
	while (i < config->number_of_coders)
	{
		pthread_mutex_destroy(&config->dongles[i].mutex);
		pthread_cond_destroy(&config->dongles[i].cond);
		i++;
	}
	pthread_mutex_destroy(&config->log_mutex);
	pthread_mutex_destroy(&config->state_mutex);
	free(config->dongles);
	free(coders);
}
