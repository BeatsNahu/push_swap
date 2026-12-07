/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotate_moves_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alopez-t <alopez-t@student.42barcelona.co  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 10:07:10 by alopez-t          #+#    #+#             */
/*   Updated: 2026/11/22 10:13:00 by alopez-t         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "checker.h"

static void	rotate(t_stack **stack)
{
	t_stack	*second;

	second = (*stack)->next;
	(*stack) = second;
}

void	ra_bonus(t_stack **a, t_stack **b)
{
	(void)b;
	if (!a || !*a || (*a)->next == *a)
		return ;
	rotate(a);
}

void	rb_bonus(t_stack **a, t_stack **b)
{
	(void)a;
	if (!b || !*b || (*b)->next == *b)
		return ;
	rotate(b);
}

void	rr_bonus(t_stack **a, t_stack **b)
{
	if (a && *a && (*a)->next != *a)
		rotate(a);
	if (b && *b && (*b)->next != *b)
		rotate(b);
}
