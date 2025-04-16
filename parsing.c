/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: djuarez <djuarez@student.42barcelona.      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/31 09:00:56 by djuarez           #+#    #+#             */
/*   Updated: 2025/04/14 18:32:01 by djuarez          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static inline bool	is_digit(char c)
{
	return (c >= '0' && c<= '9');
}
static inline bool	is_space(char c)
{
	return ((c >= 9 && c <= 13) || 32 == c);
}

static const char	*valid_imput(const char *str) // check for negatives
{
	int	len;
	const char	*number;

	len = 0;
	while (is_space(*str))
		++str;
	if (*str == '+')
		++str;
	else if (*str == '-')
		error_exit("feed me only with positive values u suck!");
	if (!is_digit(*str))
		error_exit("the imput is not a correct digit");
	number = str; // search for actual number after ignore spaces and other characters
	while (is_digit(*str++))
		++len;
	if (len > 10)
		error_exit("the value is to big, INT_MAX is the limit");
	return (number);
}

static long	ft_atol(const char *str)
{
	long	num;

	num  = 0;
	str =  valid_imput(str);
	while (is_digit(*str))
		num = (num * 10) + (*str++ - '0');
	if (num > INT_MAX)
		error_exit("the value is too big, INT_MAX is the limit");
	return (num);
}

void	parse_input(t_table *table, char **argv)
{
	// *1000 is the time in miniseconds
	table->philo_nbr = ft_atol(argv[1]);
	table->time_to_die = ft_atol(argv[2]) * 1000;
	table->time_to_eat = ft_atol(argv[3]) * 1000;
	table->time_to_sleep = ft_atol(argv[4]) * 1000;
	if (table->time_to_die < 60000 
			|| table->time_to_eat < 60000 
			|| table->time_to_sleep < 60000)
		error_exit("use timesttamps major than 60ms");
	if (argv[5])
		table->nbr_limit_meals = ft_atol(argv[5]);
	else
		table->nbr_limit_meals = -1;
	 
}
