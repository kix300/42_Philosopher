/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kduroux <kduroux@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/29 14:08:25 by kduroux           #+#    #+#             */
/*   Updated: 2025/02/04 13:25:15 by kduroux          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"
#include "pthread.h"

void	*monitor_routine(void	*arg);
void	*ft_routine(void *arg);

void	*monitor_routine(void	*arg)
{
	t_philo		*philo;
	int			i;

	philo = (t_philo *) arg;
	i = 0;
	while (1)
	{
		if (ft_get_time() - philo->last_meal
			>= philo[i].time_to_die)
			return (ft_print("died", &philo[i]), ft_set_dead(philo), NULL);
		if (ft_check_eat(philo))
			return (ft_set_dead(philo), NULL);
		i = (i + 1) % philo->num_of_philo;
	}
	return (NULL);
}

void	*ft_routine(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	if (philo->num_of_philo == 1)
	{
		pthread_mutex_lock(philo->fork_right);
		ft_print("has taken a fork", philo);
		pthread_mutex_unlock(philo->fork_left);
		return (philo);
	}
	while (!ft_check_dead(philo))
	{
		ft_take_fork(philo);
		ft_eat(philo);
		pthread_mutex_unlock(philo->fork_right);
		pthread_mutex_unlock(philo->fork_left);
		ft_print("is sleeping", philo);
		ft_usleep(philo->time_to_sleep, philo);
		ft_print("is thinking", philo);
	}
	return (philo);
}
