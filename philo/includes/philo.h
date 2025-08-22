/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kduroux <kduroux@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/29 14:55:14 by kduroux           #+#    #+#             */
/*   Updated: 2025/02/04 13:05:30 by kduroux          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H
# include <pthread.h>
# include <stdio.h>
# include <sys/time.h>
# include <signal.h>
# include <unistd.h>
# define PHILO_MAX 200

typedef unsigned long long	t_time;
typedef struct s_monitor	t_monitor ;
typedef struct s_philo		t_philo ;

typedef struct s_monitor
{
	t_philo			*philo;
	int				num_of_philo;
	int				died;
	pthread_t		monitor_pthread;
	pthread_mutex_t	mutex_die;
	pthread_mutex_t	mutex_eat;
	pthread_mutex_t	mutex_print;
}					t_monitor;

typedef struct s_philo
{
	int				num_of_philo;
	int				id;
	unsigned long	start_time;
	unsigned long	time_to_die;
	int				time_to_eat;
	int				is_eating;
	unsigned long	last_meal;
	int				num_times_to_eat;
	int				meals_eaten;
	int				time_to_sleep;
	int				*dead;
	t_monitor		*monitor;
	pthread_t		thread_id;
	pthread_mutex_t	*mutex_die;
	pthread_mutex_t	*mutex_eat;
	pthread_mutex_t	*mutex_print;
	pthread_mutex_t	*fork_right;
	pthread_mutex_t	*fork_left;

}					t_philo;

//utils.c
unsigned long	ft_get_time(void);
int				ft_check_dead(t_philo *philo);
void			ft_print(char *str, t_philo *philo);
int				ft_check_eat(t_philo *philo);
int				ft_usleep(unsigned long milliseconds, t_philo *philo);

//lock_unlock.c
void			ft_set_dead(t_philo *philo);
void			ft_take_fork(t_philo *philo);
void			ft_eat(t_philo *philo);
int				ft_atoi(const char *nptr);

//routine.c
void			*ft_routine(void *arg);
void			*monitor_routine(void	*arg);

//thread.c
void			destroy_all(t_monitor *monitor, pthread_mutex_t *fork);
void			thread_create(t_philo *philo, t_monitor *monitor,
					pthread_mutex_t *fork);

//inputs.c
void			init_val_in_philo(t_philo *philo, t_monitor *monitor,
					pthread_mutex_t *fork);
void			init_input(t_philo *philo, int ac, char **av);
void			init_monitor(t_monitor *monitor, t_philo *philo);
int				valid_args(int ac, char **av);
int				ft_check_args(int ac, char **av);

#endif
