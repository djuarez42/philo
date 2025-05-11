/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: djuarez <djuarez@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/31 07:45:11 by djuarez           #+#    #+#             */
/*   Updated: 2025/05/07 17:30:10 by djuarez          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h> // printf
#include <stdlib.h> // malloc, free
#include <unistd.h> // write, usleep
#include <stdbool.h> // boolians, true, false 
#include <pthread.h> // mutx inint, destroy, lock, unlock
#include <sys/time.h> //gettimeofday
#include <limits.h> // INT_MAX
#include <errno.h> // error functions

//ANSI escape sequences
#define RST "\033[0m"/* Reset to default color */
#define RED "\033[1;31m"/* Bold Red */
#define G   "\033[1;32m"/* Bold Green */
#define Y   "\033[1;33m"/* Bold Yellow */
#define B   "\033[1;34m"/* Bold Blue */
#define M   "\033[1;35m"/* Bold Magenta */
#define C   "\033[1;36m"/* Bold Cyan */
#define W   "\033[1;37m"/* Bold White */

//Write function macro
#define DEBUG_MODE	0

//PHILO STATES
typedef enum e_status
{
	EATING,
	SLEEPING,
	THINKING,
	TAKE_FIRST_FORK,
	TAKE_SECOND_FORK,
	DIED,
}		t_philo_status;

//OPCODE for mutex | thread functions
typedef enum e_opcode
{
	LOCK,
	UNLOCK,
	INIT,
	DESTROY,
	CREATE,
	JOIN,
	DETACH,
}		t_opcode;

//OPCODE for gettime
typedef enum e_time_code
{
	SECOND,
	MILLISECOND,
	MICROSECOND,
}		t_time_code;

//***structures***
typedef pthread_mutex_t	t_mtx;

//***iou for compiler
typedef struct s_table	t_table;

//Fork mutex
typedef struct s_fork
{
	t_mtx	fork;
	int		fork_id;

}		t_fork;

//Philo structure
typedef struct s_philo
{
	int			id;
	long		meals_counter;
	bool		full;
	long		last_meal_time; // time passed from last meal
	t_fork		*first_fork;
	t_fork		*second_fork;
	pthread_t	thread_id; // a philo is a thread
	t_mtx		philo_mutex; // useful for races with the monitor
	t_table		*table;
}		t_philo;

//Table structure
struct s_table
{
	long		philo_nbr;
	long		time_to_die;
	long		time_to_eat;
	long		time_to_sleep;
	long		nbr_limit_meals; // [5] optional parameter
	long		start_simulation;//time simulation start;
	bool		end_simulation;//when a philo dies or when all philos are full;
	bool		all_threads_ready;// to synchro philos
	long		threads_running_nbr;//increase variable with all threads running
	t_mtx		table_mutex;// to avoid races while readin from table
	t_mtx		write_mutex;// to write philo status in order avoid races
	t_fork		*forks; //array to forks
	t_philo		*philos; // array to philosophers
	pthread_t	monitor; // monitor searchinf for dead
};

//***Funtions prototypes***

//**utils**
void	error_exit(const char *error);
long	gettime(t_time_code time_code);
void	precise_usleep(long usec, t_table *table);
void	write_status(t_philo_status status, t_philo *philo, bool debug);
void	clean(t_table *table);

//**parsing**
void	parse_input(t_table *table, char **argv);
//**Init**
void	data_init(t_table *table);
//**Dinner start**
void	dinner_start(t_table *table);
//**Safe functions**
void	safe_thread_handle(pthread_t *thread, void *(*foo)(void *),
			void *data, t_opcode opcode);
void	safe_mutex_handle(t_mtx *mutex, t_opcode opcode);
void	*safe_malloc(size_t bytes);
//**Synchro utils**
void	wait_all_threads(t_table *table);
bool	all_threads_running(t_mtx *mutex, long *threads,
			long philo_nbr);
void	increase_long(t_mtx *mutex, long *value);
//**Monitor**
void	*monitor_dinner(void *data);
//**Fairness**
void	thinking(t_philo *philo, bool pre_simulation);
//**Setters & getters**
void	set_bool(t_mtx *mutex, bool *dest, bool value);
bool	get_bool(t_mtx *mutex, bool *value);
long	get_long(t_mtx *mutex, long *value);
void	set_long(t_mtx *mutex, long *dest, long value);
bool	simulation_finished(t_table *table);