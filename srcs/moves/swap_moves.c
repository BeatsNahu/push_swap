/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   swap_moves.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alopez-t <alopez-t@student.42barcelona.co  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 10:17:39 by alopez-t          #+#    #+#             */
/*   Updated: 2026/11/18 19:50:00 by alopez-t         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	swap(t_stack **stack)
{
	t_stack	*first;
	t_stack	*second;

	if ((!stack || !*stack) || (*stack)->next == *stack)
		return ;
	if ((*stack)->next->next == *stack)
	{
		*stack = (*stack)->next;
		return ;
	}
	first = *stack;
	second = first->next;
	first->next = second->next;
	second->next->previous = first;
	second->previous = first->previous;
	first->previous->next = second;
	second->next = first;
	first->previous = second;
	*stack = second;
}

void	sa(t_stack **a)
{
	if (!a || !*a || (*a)->next == *a)
		return ;
	swap(a);
	ft_printf("sa\n");
	(*a)->alg_data->sa++;
}

void	sb(t_stack **b)
{
	if (!b || !*b || (*b)->next == *b)
		return ;
	swap(b);
	ft_printf("sb\n");
	(*b)->alg_data->sb++;
}

void	ss(t_stack **a, t_stack **b)
{
	if ((!a || !*a || (*a)->next == *a)
		&& (!b || !*b || (*b)->next == *b))
		return ;
	if (a && *a && (*a)->next != *a)
		swap(a);
	if (b && *b && (*b)->next != *b)
		swap(b);
	ft_printf("ss\n");
	if (a && *a)
		(*a)->alg_data->ss++;
	else if (b && *b)
		(*b)->alg_data->ss++;
}
