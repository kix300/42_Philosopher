/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lock_unlock.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kduroux <kduroux@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/31 12:13:08 by kduroux           #+#    #+#             */
/*   Updated: 2025/01/31 12:15:12 by kduroux          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"
#include "pthread.h"
#include <unistd.h>

void			ft_set_dead(t_philo *philo);
void			ft_take_fork(t_philo *philo);
void			ft_eat(t_philo *philo);
int				ft_atoi(const char *nptr);

void	ft_set_dead(t_philo *philo)
{
	pthread_mutex_lock(philo->mutex_die);
	*philo->dead = 1;
	pthread_mutex_unlock(philo->mutex_die);
}

void	ft_take_fork(t_philo *philo)
{
	if (philo->id % 2 == 0)
	{
		usleep(500);
		pthread_mutex_lock(philo->fork_right);
		ft_print("has taken a fork", philo);
		pthread_mutex_lock(philo->fork_left);
		ft_print("has taken a fork", philo);
	}
	else
	{
		pthread_mutex_lock(philo->fork_left);
		ft_print("has taken a fork", philo);
		pthread_mutex_lock(philo->fork_right);
		ft_print("has taken a fork", philo);
	}
}

void	ft_eat(t_philo *philo)
{
	ft_print("is eating", philo);
	philo->is_eating = 1;
	pthread_mutex_lock(philo->mutex_eat);
	philo->meals_eaten++;
	philo->last_meal = ft_get_time();
	pthread_mutex_unlock(philo->mutex_eat);
	ft_usleep(philo->time_to_eat, philo);
	philo->is_eating = 0;
}

int	ft_atoi(const char *nptr)
{
	int	i;
	int	res;
	int	sign;

	i = 0;
	res = 0;
	sign = 1;
	while ((nptr[i] >= 9 && nptr[i] <= 13) || nptr[i] == 32)
		i++;
	if (nptr[i] == '+' && nptr[i + 1] != '-')
		i++;
	if (nptr[i] == '-')
	{
		sign = -1;
		i++;
	}
	while (nptr[i] >= 48 && nptr[i] <= 57)
	{
		res = res * 10 + nptr[i] - '0';
		i++;
	}
	return (res * sign);
}
