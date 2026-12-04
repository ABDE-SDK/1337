/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ymaati <ymaati@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 13:39:15 by ymaati            #+#    #+#             */
/*   Updated: 2026/12/04 15:49:48 by ymaati           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

typedef struct s_depo
{
	int	*stack_a;
	int	*stack_b;
	int	algo_mode;//1 => adaptive,2=> simple, 3=> medium, 4=>complex.
	int	is_benchmark;//bool
} t_depo;

typedef struct s_stash
{
	int	num;
	s_stash	*next;
} t_stash;

typedef struct s_queue
{
	s_stash	*head;
	s_stash	*tail;
} t_queue;

# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <limits.h>
# include "./libft/libft.h"

void	error(void);

# endif
