/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dinner.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: djuarez <djuarez@student.42barcelona.      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/16 20:37:19 by djuarez           #+#    #+#             */
/*   Updated: 2025/04/24 17:55:51 by djuarez          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

void	*dinner_simulation(void *data)
{
	t_philo	*philo;

	philo = (t_philo *)data;
	//spinlock
	wait_all_threads(philo->table);
	//set last meal time 
	while (!simulation_finished(philo->table))
	{
		//1) am i full?
		if (philo->full) // TO DO thread safe?
			break ;
		//2) eat
		eat(philo);
		//3) sleep ->  precise usleep (completed) // write _status 


		//4) think
		thinking(philo) //  TO DO 
	}

	return (NULL);
}

void	dinner_start(t_table *table)
{
	int	i;

	i = -1
	if (0 == table->nbr_limit_meals)
		return ;
	else if (1 == table->philo_nbr)
		; //TO DO
	else
	{
		while (++i < table->philo_nbr)
			safe_thread_handle(&table->philos[i].thread_id, dinner_simulation,
			 &table->philos[i], CREATE);
	}
	//start of simulation
	table->start_simulation = gettime(MILLISECOND);
	//now all threads are ready!
	set_bool(&table->table_mutex, &table->all_threads_ready, true);
	//wait for everyone
	i = -1;
	while (++i < table->philo_nbr)
		safe_thread_handle(&table->philos[i].thread_id, NULL, NULL, JOIN);
	// if we manage to reach this line, all philos are FULL!
}	
