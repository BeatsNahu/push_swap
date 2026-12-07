/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alopez-t <alopez-t@student.42barcelona.co  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/17 22:19:47 by alopez-t          #+#    #+#             */
/*   Updated: 2026/11/21 12:45:00 by alopez-t         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	get_distance(t_stack *stack, t_stack *target)
{
	int	dist;

	dist = 0;
	while (stack != target)
	{
		dist++;
		stack = stack->next;
	}
	return (dist);
}

static t_stack	*get_min_node(t_stack *stack)
{
	t_stack	*min;
	t_stack	*curr;

	if (!stack)
		return (NULL);
	min = stack;
	curr = stack->next;
	while (curr != stack)
	{
		if (curr->index < min->index)
			min = curr;
		curr = curr->next;
	}
	return (min);
}

static void	push_min_to_b(t_stack **a, t_stack **b)
{
	t_stack	*min;

	min = get_min_node(*a);
	if (get_distance(*a, min) <= stack_size(*a) / 2)
	{
		while (*a != min)
			ra(a);
	}
	else
	{
		while (*a != min)
			rra(a);
	}
	pb(a, b);
}

void	sort_simple(t_stack **a, t_stack **b)
{
	if (!a || !*a || stack_size(*a) <= 1)
		return ;
	if (stack_size(*a) == 2)
	{
		if ((*a)->index > (*a)->next->index)
			sa(a);
		return ;
	}
	while (stack_size(*a) > 3 && compute_disorder(a) > 0.0f)
		push_min_to_b(a, b);
	if (compute_disorder(a) > 0.0f)
		sort_three(a);
	while (*b)
		pa(a, b);
}
