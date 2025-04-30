/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: djuarez <djuarez@student.42barcelona.      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/26 16:19:19 by djuarez           #+#    #+#             */
/*   Updated: 2025/04/29 19:55:34 by djuarez          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

//               t_die
// last_meal______________last_meal        

static	bool	philo_died(t_philo *philo)
{
	long	elapsed;
	long	t_to_die;
	
	if (get_bool(&philo->philo_mutex, &philo->full))
		return (false);
	elapsed = gettime(MILLISECOND) - get_long(&philo->philo_mutex, 
			&philo->last_meal_time);
	t_to_die = philo->table->time_to_die / 1000;//1000 to get micro sec
	if (elapsed > t_to_die)
		return (true);
	return (false);


}

void	*monitor_dinner(void *data)
{
	int	i;
	t_table	*table;

	table = (t_table *)data;
	//make sure all philos are running
	while (!all_threads_running(&table->table_mutex, 
				&table->threads_running_nbr, table->philo_nbr))
		;
	while (!simulation_finished(table))
	{
		i = -1;
		while (++i < table->philo_nbr && !simulation_finished(table))
		{
			if (philo_died(table->philos + i)) // TO DO 
			{
				set_bool(&table->table_mutex, 
						&table->end_simulation, true);
				write_status(DIED, table->philos + i, DEBUG_MODE);
			}

		}

	}
	return (NULL);	
}
