/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   r_rotate_moves.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alopez-t <alopez-t@student.42barcelona.co  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 10:18:12 by alopez-t          #+#    #+#             */
/*   Updated: 2026/11/18 19:50:00 by alopez-t         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	r_rotate(t_stack **stack)
{
	t_stack	*last;

	last = (*stack)->previous;
	(*stack) = last;
}

void	rra(t_stack **a)
{
	if (!a || !*a || (*a)->next == *a)
		return ;
	r_rotate(a);
	ft_printf("rra\n");
	(*a)->alg_data->rra++;
}

void	rrb(t_stack **b)
{
	if (!b || !*b || (*b)->next == *b)
		return ;
	r_rotate(b);
	ft_printf("rrb\n");
	(*b)->alg_data->rrb++;
}

void	rrr(t_stack **a, t_stack **b)
{
	if ((!a || !*a || (*a)->next == *a)
		&& (!b || !*b || (*b)->next == *b))
		return ;
	if (a && *a && (*a)->next != *a)
		r_rotate(a);
	if (b && *b && (*b)->next != *b)
		r_rotate(b);
	ft_printf("rrr\n");
	if (a && *a)
		(*a)->alg_data->rrr++;
	else if (b && *b)
		(*b)->alg_data->rrr++;
}
