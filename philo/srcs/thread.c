/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   thread.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kduroux <kduroux@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/04 11:43:59 by kduroux           #+#    #+#             */
/*   Updated: 2025/02/04 12:05:30 by kduroux          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

void	destroy_all(t_monitor *monitor, pthread_mutex_t *fork);
void	thread_create(t_philo *philo, t_monitor *monitor,
			pthread_mutex_t *fork);

void	thread_create(t_philo *philo, t_monitor *monitor,
			pthread_mutex_t *fork)
{
	int	i;

	if (pthread_create(&monitor->monitor_pthread, NULL,
			monitor_routine, monitor->philo))
		destroy_all(monitor, fork);
	i = 0;
	while (i < philo->num_of_philo)
	{
		if (pthread_create(&philo[i].thread_id, NULL,
				ft_routine, &philo[i]) != 0)
			destroy_all(monitor, fork);
		i++;
	}
	if (pthread_join(monitor->monitor_pthread, NULL))
		destroy_all(monitor, fork);
	i = 0;
	while (i < philo->num_of_philo)
	{
		if (pthread_join(philo[i].thread_id, NULL))
			destroy_all(monitor, fork);
		i++;
	}
}

void	destroy_all(t_monitor *monitor, pthread_mutex_t *fork)
{
	int	i;

	i = 0;
	while (i < monitor->philo->num_of_philo)
	{
		pthread_mutex_destroy(&fork[i]);
		i++;
	}
	pthread_mutex_destroy(&monitor->mutex_die);
	pthread_mutex_destroy(&monitor->mutex_eat);
	pthread_mutex_destroy(&monitor->mutex_print);
}
