/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   swap_moves_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alopez-t <alopez-t@student.42barcelona.co  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 10:10:35 by alopez-t          #+#    #+#             */
/*   Updated: 2026/11/22 11:56:18 by alopez-t         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "checker.h"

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

void	sa_bonus(t_stack **a, t_stack **b)
{
	(void)b;
	if (!a || !*a || (*a)->next == *a)
		return ;
	swap(a);
}

void	sb_bonus(t_stack **a, t_stack **b)
{
	(void)a;
	if (!b || !*b || (*b)->next == *b)
		return ;
	swap(b);
}

void	ss_bonus(t_stack **a, t_stack **b)
{
	if (a && *a && (*a)->next != *a)
		swap(a);
	if (b && *b && (*b)->next != *b)
		swap(b);
}
