/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_stack.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alluther <alluther@student.42barcelon      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 18:24:22 by alluther          #+#    #+#             */
/*   Updated: 2026/11/22 18:24:24 by alluther         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	free_alg_data(t_data *data)
{
	if (!data)
		return ;
	if (data->medium_data)
		free(data->medium_data);
	free(data);
}

static void	clear_stack(t_stack **stack)
{
	t_stack	*current;
	t_stack	*next_node;

	if (!stack || !*stack)
		return ;
	current = *stack;
	if ((*stack)->previous)
		(*stack)->previous->next = NULL;
	while (current != NULL)
	{
		next_node = current->next;
		free(current);
		current = next_node;
	}
	*stack = NULL;
}

void	free_stacks(t_stack **a, t_stack **b)
{
	t_data	*data;

	data = NULL;
	if (a && *a)
		data = (*a)->alg_data;
	else if (b && *b)
		data = (*b)->alg_data;
	clear_stack(a);
	clear_stack(b);
	free_alg_data(data);
}

void	free_stack(t_stack **stack)
{
	free_stacks(stack, NULL);
}
