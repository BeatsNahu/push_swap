/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotate_moves.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alopez-t <alopez-t@student.42barcelona.co  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 10:17:58 by alopez-t          #+#    #+#             */
/*   Updated: 2026/11/18 19:50:00 by alopez-t         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	rotate(t_stack **stack)
{
	t_stack	*second;

	second = (*stack)->next;
	(*stack) = second;
}

void	ra(t_stack **a)
{
	if (!a || !*a || (*a)->next == *a)
		return ;
	rotate(a);
	ft_printf("ra\n");
	(*a)->alg_data->ra++;
}

void	rb(t_stack **b)
{
	if (!b || !*b || (*b)->next == *b)
		return ;
	rotate(b);
	ft_printf("rb\n");
	(*b)->alg_data->rb++;
}

void	rr(t_stack **a, t_stack **b)
{
	if ((!a || !*a || (*a)->next == *a)
		&& (!b || !*b || (*b)->next == *b))
		return ;
	if (a && *a && (*a)->next != *a)
		rotate(a);
	if (b && *b && (*b)->next != *b)
		rotate(b);
	ft_printf("rr\n");
	if (a && *a)
		(*a)->alg_data->rr++;
	else if (b && *b)
		(*b)->alg_data->rr++;
}
