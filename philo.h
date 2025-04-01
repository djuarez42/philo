/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: djuarez <djuarez@student.42barcelona.      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/31 07:45:11 by djuarez           #+#    #+#             */
/*   Updated: 2025/04/01 08:58:57 by djuarez          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h> // printf
#include <stdlib.h> // malloc free
#include <unistd.h> // write, usleep
#include <stdbool.h> 
#include <pthread.h> // mutx inint destroy lock unlock
#include <sys/time.h> //gettimeofday


typedef enum	e_opcode
{
	LOCK,
	UNLOCK,
	INIT,
	DESTROY,
	CREATE,
	JOIN,
	DETACH,
}		t_opcode;
//***structures***
typdef pthread_mutex_t t_mtx;

//***iou for compiler
typedef struct	s_table	t_table;

//FORK
typedef struct	s_fork
{
	t_mtx	fork;
	int	fork_id;

}		t_fork 

//PHILOSOPHERS
typedef struct	s_philo
{
	int	id;
	long	meals_counter;
	bool	full;
	t_fork	*left_fork;
	t_fork	*right_fork;
	pthread_t	thread_id; // a philo is a thread
}		t_philo

//***table***
typedef	struct s_table
{
	long	philo_nbr;
	long	time_to_die;
	long	time_to_eat;
	long	time_to_sleep;
	long	nbr_limit_meals; // [5] | FLAG if -1
	long	start_simulation; //time simulation start;
	bool	end_simulation // active when a philo dies or when all philos are full;
	t_fork	*forks; //array to forks
	t_philo	*philos;
}		t_table;

//**utils
void    error_exit(const char *error);
