/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   synchro_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: djuarez <djuarez@student.42barcelona.      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/20 14:49:11 by djuarez           #+#    #+#             */
/*   Updated: 2025/04/20 16:28:27 by djuarez          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

//spinlock to synch philos start
void	wait_all_threads(t_table *table)
{
	while (!get_bool*(&table->table_mutex, &table->all_threads_ready)
			;//spinlock
}
