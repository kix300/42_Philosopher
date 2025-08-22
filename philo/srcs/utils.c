/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kduroux <kduroux@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/04 14:30:35 by kduroux           #+#    #+#             */
/*   Updated: 2025/02/04 13:17:25 by kduroux          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

unsigned long	ft_get_time(void);
int				ft_check_dead(t_philo *philo);
void			ft_print(char *str, t_philo *philo);
int				ft_check_eat(t_philo *philo);
int				ft_usleep(unsigned long milliseconds, t_philo *philo);

unsigned long	ft_get_time(void)
{
	struct timeval	tv;
	long			time;

	gettimeofday(&tv, NULL);
	time = tv.tv_sec * 1000 + tv.tv_usec / 1000;
	return (time);
}

int	ft_usleep(unsigned long milliseconds, t_philo *philo)
{
	unsigned long	start;

	start = ft_get_time();
	while ((ft_get_time() - start) < milliseconds)
	{
		if (ft_check_dead(philo))
			return (1);
		usleep(500);
	}
	return (0);
}

int	ft_check_dead(t_philo *philo)
{
	pthread_mutex_lock(philo->mutex_die);
	if (*philo->dead == 1)
	{
		pthread_mutex_unlock(philo->mutex_die);
		return (1);
	}
	pthread_mutex_unlock(philo->mutex_die);
	return (0);
}

int	ft_check_eat(t_philo *philo)
{
	int	k;
	int	count;

	if (philo->num_times_to_eat == -1)
		return (0);
	pthread_mutex_lock(philo->mutex_eat);
	k = 0;
	count = 0;
	while (k < philo->num_of_philo)
	{
		if (philo[k].meals_eaten >= philo[k].num_times_to_eat)
			count++;
		k++;
	}
	if (count == philo->num_of_philo)
	{
		pthread_mutex_unlock(philo->mutex_eat);
		return (1);
	}
	pthread_mutex_unlock(philo->mutex_eat);
	return (0);
}

void	ft_print(char *str, t_philo *philo)
{
	pthread_mutex_lock(philo->mutex_print);
	if (!ft_check_dead(philo))
		printf("%ld %d %s\n", (ft_get_time() - philo->start_time),
			philo->id, str);
	pthread_mutex_unlock(philo->mutex_print);
}
