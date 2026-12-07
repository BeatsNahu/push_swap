/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   r_rotate_moves_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alopez-t <alopez-t@student.42barcelona.co  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 10:09:21 by alopez-t          #+#    #+#             */
/*   Updated: 2026/11/22 11:56:38 by alopez-t         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "checker.h"

static void	r_rotate(t_stack **stack)
{
	t_stack	*last;

	last = (*stack)->previous;
	(*stack) = last;
}

void	rra_bonus(t_stack **a, t_stack **b)
{
	(void)b;
	if (!a || !*a || (*a)->next == *a)
		return ;
	r_rotate(a);
}

void	rrb_bonus(t_stack **a, t_stack **b)
{
	(void)a;
	if (!b || !*b || (*b)->next == *b)
		return ;
	r_rotate(b);
}

void	rrr_bonus(t_stack **a, t_stack **b)
{
	if (a && *a && (*a)->next != *a)
		r_rotate(a);
	if (b && *b && (*b)->next != *b)
		r_rotate(b);
}
