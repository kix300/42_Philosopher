/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kduroux <kduroux@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/29 15:32:18 by kduroux           #+#    #+#             */
/*   Updated: 2025/02/04 13:13:40 by kduroux          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

int	main(int ac, char **av)
{
	t_philo			philo[PHILO_MAX];
	t_monitor		monitor;
	pthread_mutex_t	fork[PHILO_MAX];
	int				i;

	if (ac != 5 && ac != 6)
		return (printf("number philo, ttd, tte, tts, []\n"), 1);
	if (ft_check_args(ac, av))
		return (1);
	init_input(philo, ac, av);
	init_val_in_philo(philo, &monitor, fork);
	init_monitor(&monitor, philo);
	i = 0;
	while (i < ft_atoi(av[1]))
	{
		pthread_mutex_init(&fork[i], NULL);
		i++;
	}
	thread_create(philo, &monitor, fork);
	destroy_all(&monitor, fork);
	return (0);
}
