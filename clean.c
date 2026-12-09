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