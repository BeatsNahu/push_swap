/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alopez-t <alopez-t@student.42barcelona.co  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 20:11:01 by alopez-t          #+#    #+#             */
/*   Updated: 2026/11/23 17:20:44 by alluther         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CHECKER_H
# define CHECKER_H

# include "push_swap.h"

typedef struct s_op
{
	char	*name;
	void	(*func)(t_stack **a, t_stack **b);
}			t_op;

char	*get_next_line(int fd);
int		execute_op(char *line, t_stack **a, t_stack **b);

void	sa_bonus(t_stack **a, t_stack **b);
void	sb_bonus(t_stack **a, t_stack **b);
void	ss_bonus(t_stack **a, t_stack **b);
void	pa_bonus(t_stack **a, t_stack **b);
void	pb_bonus(t_stack **a, t_stack **b);
void	ra_bonus(t_stack **a, t_stack **b);
void	rb_bonus(t_stack **a, t_stack **b);
void	rr_bonus(t_stack **a, t_stack **b);
void	rra_bonus(t_stack **a, t_stack **b);
void	rrb_bonus(t_stack **a, t_stack **b);
void	rrr_bonus(t_stack **a, t_stack **b);

#endif
