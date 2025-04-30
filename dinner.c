/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dinner.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: djuarez <djuarez@student.42barcelona.      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/16 20:37:19 by djuarez           #+#    #+#             */
/*   Updated: 2025/04/26 19:53:12 by djuarez          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"
// TO DO
static void	thinking(t_philo *philo)
{
	write_status(THINKING, philo, DEBUG_MODE);
}

//lone_philo-> 1)fake lock the fork 2)sleep until the monitor will bust it
void	*lone_philo(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	wait_all_threads(philo->table);
	set_long(&philo->philo_mutex, &philo->last_meal_time, 
			gettime(MILLISECOND));
	increase_long(&philo->table->table_mutex, 
			&philo->table->threads_running_nbr);
	write_status(TAKE_FIRST_FORK, philo, DEBUG_MODE);
	while (!simulation_finished(philo->table))
		usleep(200);
	return (NULL);
}

static void	eat(t_philo *philo)
{
	//1 taking forks
	safe_mutex_handle(&philo->first_fork->fork, LOCK);
	write_status(TAKE_FIRST_FORK, philo, DEBUG_MODE);
	safe_mutex_handle(&philo->second_fork->fork, LOCK);
	write_status(TAKE_SECOND_FORK, philo, DEBUG_MODE);
	//2 eat, write eat, update last meal, update meals counter
	set_long(&philo->philo_mutex, &philo->last_meal_time, gettime(MILLISECOND));//save time when philo have eat
	philo->meals_counter++;
	write_status(EATING, philo, DEBUG_MODE);
	precise_usleep(philo->table->time_to_eat, philo->table);//specified amount of time when a philo is eating
	if (philo->table->nbr_limit_meals > 0
		&& philo->meals_counter == philo->table->nbr_limit_meals)
		set_bool(&philo->philo_mutex, &philo->full, true); // vrified if philo have reach the amount of limit
	//3release the forks                                       // meals and set bool to thrue if the amount has been reached
	safe_mutex_handle(&philo->first_fork->fork, UNLOCK);
	safe_mutex_handle(&philo->second_fork->fork, UNLOCK);
}




void	*dinner_simulation(void *data)
{
	t_philo	*philo;

	philo = (t_philo *)data;
	//spinlock
	wait_all_threads(philo->table);

	//set time last meal
	set_long(&philo->philo_mutex, &philo->last_meal_time, 
			gettime(MILLISECOND));
	//sychro with monitor
	//increase a table variable with all threads running
	increase_long(&philo->table->table_mutex, 
			philo->table->threads_running_nbr);// TO DO 
	
	
	//set last meal time 
	while (!simulation_finished(philo->table))
	{
		//1) am i full?
		if (philo->full) // TO DO thread safe?
			break ;
		//2) eat
		eat(philo);
		//3) sleep ->  precise usleep (completed) // write _status(completed) 
		write_status(SLEEPING, philo, DEBUG_MODE);
		precise_usleep(philo->table->time_to_sleep, philo->table);


		//4) think
		thinking(philo); //  TO DO 
	}

	return (NULL);
}

void	dinner_start(t_table *table)
{
	int	i;

	i = -1;
	if (0 == table->nbr_limit_meals)
		return ;
	else if (1 == table->philo_nbr)
		safe_thread_handle(&table->philos[0].thread_id, lone_philo, 
				&table->philos[0], CREATE);
	else
	{
		while (++i < table->philo_nbr)
			safe_thread_handle(&table->philos[i].thread_id, dinner_simulation,
			 &table->philos[i], CREATE);
	}
	//MONITOR
	safe_thread_handle(&table->monitor, monitor_dinner, table, CREATE);// TO DO 
	//start of simulation
	table->start_simulation = gettime(MILLISECOND);
	//now all threads are ready!
	set_bool(&table->table_mutex, &table->all_threads_ready, true);
	//wait for everyone
	i = -1;
	while (++i < table->philo_nbr)
		safe_thread_handle(&table->philos[i].thread_id, NULL, NULL, JOIN);
	// if we manage to reach this line, all philos are FULL!
	set_bool(&table->table_mutex, &table->end_simulation, true);
	//Join monitor
	safe_threat_handle(table->monitor, NULL, NULL, JOIN);
}

