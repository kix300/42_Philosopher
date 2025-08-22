/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   inputs.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kduroux <kduroux@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/29 14:02:59 by kduroux           #+#    #+#             */
/*   Updated: 2025/02/04 13:10:19 by kduroux          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"
#include "pthread.h"

void	init_val_in_philo(t_philo *philo, t_monitor *monitor,
			pthread_mutex_t *fork);
void	init_input(t_philo *philo, int ac, char **av);
void	init_monitor(t_monitor *monitor, t_philo *philo);
int		valid_args(int ac, char **av);
int		ft_check_args(int ac, char **av);

void	init_input(t_philo *philo, int ac, char **av)
{
	int	i;

	i = 0;
	while (i < ft_atoi(av[1]))
	{
		philo[i].num_of_philo = ft_atoi(av[1]);
		philo[i].time_to_die = ft_atoi(av[2]);
		philo[i].time_to_eat = ft_atoi(av[3]);
		philo[i].time_to_sleep = ft_atoi(av[4]);
		if (ac == 6)
			philo[i].num_times_to_eat = ft_atoi(av[5]);
		else
			philo[i].num_times_to_eat = -1;
		i++;
	}
}

void	init_val_in_philo(t_philo *philo, t_monitor *monitor,
			pthread_mutex_t *fork)
{
	int	i;

	i = 0;
	while (i < philo->num_of_philo)
	{
		philo[i].last_meal = ft_get_time();
		philo[i].start_time = ft_get_time();
		philo[i].fork_left = &fork[i];
		philo[i].fork_right = &fork[(i + 1) % philo->num_of_philo];
		philo[i].meals_eaten = 0;
		philo[i].id = i + 1;
		philo[i].is_eating = 0;
		philo[i].dead = &monitor->died;
		philo[i].mutex_die = &monitor->mutex_die;
		philo[i].mutex_eat = &monitor->mutex_eat;
		philo[i].mutex_print = &monitor->mutex_print;
		i++;
	}
}

void	init_monitor(t_monitor *monitor, t_philo *philo)
{
	monitor->num_of_philo = philo->num_of_philo;
	monitor->philo = philo;
	monitor->died = 0;
	pthread_mutex_init(&monitor->mutex_die, NULL);
	pthread_mutex_init(&monitor->mutex_eat, NULL);
	pthread_mutex_init(&monitor->mutex_print, NULL);
}

int	valid_args(int ac, char **av)
{
	int	i;
	int	j;

	i = 1;
	if (ft_atoi(av[1]) < 0)
		return (1);
	while (i < ac)
	{
		j = 0;
		while (av[i][j])
		{
			if (!((av[i][j] >= '0' && av[i][j] <= '9')))
				return (1);
			j++;
		}
		if (ft_atoi(av[i]) <= 0)
			return (1);
		i++;
	}
	return (0);
}

int	ft_check_args(int ac, char **av)
{
	if (valid_args(ac, av) == 1)
	{
		printf("command incorrect\n");
		return (1);
	}
	return (0);
}
