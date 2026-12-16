/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tmontezu <tmontezu@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 18:13:24 by tmontezu          #+#    #+#             */
/*   Updated: 2026/12/16 17:47:02 by tmontezu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codex.h"

static int	check_arg(char *arg, int index)
{
	if (index == 8)
	{
		if (strcmp(arg, "fifo") != 0 && strcmp(arg, "edf") != 0)
			return (print_error("ERROR - Arg 8 only can be fifo/edf\n"));
		return (1);
	}
	if (is_valid_number(arg) == 0 || is_max(arg) == 0)
		return (print_error("ERROR - Invalid number\n"));
	if (index != 7 && atoi(arg) == 0)
		return (print_error("ERROR - Args 1 to 6 cannot be zero\n"));
	return (1);
}

static int	validate_args(int argc, char **argv)
{
	int	i;

	if (argc != 9)
		return (print_error("ERROR - Arguments missing\n"));
	i = 1;
	while (i < argc)
	{
		if (check_arg(argv[i], i) == 0)
			return (0);
		i++;
	}
	return (1);
}

static void run_simulation(t_config *config, t_coder *coders)
{
    pthread_t monitor;
    int       i;
    int       ret;

    i = 0;
    while (i < config->number_of_coders)
    {
        ret = pthread_create(&coders[i].thread, NULL,
                coder_routine, &coders[i]);
        if (ret != 0)
        {
            printf("Error creating thread %d\n", i);
            return;
        }
        i++;
    }

    pthread_create(&monitor, NULL, monitor_routine, coders);
    pthread_join(monitor, NULL);

    i = 0;
    while (i < config->number_of_coders)
    {
        pthread_join(coders[i].thread, NULL);
        i++;
    }
}

int	main(int argc, char **argv)
{
	t_config	config;
	t_coder		*coders;

	if (!validate_args(argc, argv))
		return (1);
	if (atoi(argv[1]) > 200)
		return (print_error("ERROR - Maximun number is 200"));
	init_config(&config, argv);
	if (!init_dongles(&config))
		return (1);
	coders = init_coders(&config);
	if (!coders)
	{
		free(config.dongles);
		return (1);
	}
	run_simulation(&config, coders);
	cleanup(&config, coders);
	return (0);
}
