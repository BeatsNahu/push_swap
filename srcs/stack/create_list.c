/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   create_list.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alluther <alluther@student.42barcelona.com>+#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/19 17:58:55 by alluther          #+#    #+#             */
/*   Updated: 2026/11/15 09:27:08 by alluther         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <stdlib.h>

static t_stack	*ft_stacklast(t_stack *head)
{
	t_stack	*tmp;

	if (!head)
		return (NULL);
	tmp = head;
	while (tmp->next != head)
		tmp = tmp->next;
	return (tmp);
}

static void	stack_add_back(t_stack **stack, t_stack *new_node)
{
	t_stack	*last;

	if (!stack || !new_node)
		return ;
	if (!*stack)
	{
		*stack = new_node;
		new_node->next = new_node;
		new_node->previous = new_node;
		return ;
	}
	last = ft_stacklast(*stack);
	last->next = new_node;
	new_node->next = *stack;
	new_node->previous = last;
	(*stack)->previous = new_node;
}

static t_stack	*stack_new(int content)
{
	t_stack	*node;

	node = malloc(sizeof(t_stack));
	if (!node)
		return (NULL);
	node->value = content;
	node->next = NULL;
	return (node);
}

static void	free_stack_or_data(t_stack **stack, t_data *data)
{
	if (!*stack)
		free(data);
	else
		free_stack(stack);
}

t_stack	*create_the_stack(int len, int *array)
{
	t_stack	*stack;
	t_stack	*new;
	t_data	*data;

	if (len <= 0 || !array)
		return (NULL);
	data = malloc(sizeof(t_data));
	if (!data)
		return (NULL);
	ft_bzero(data, sizeof(t_data));
	data->stack_len = len;
	stack = NULL;
	while (len--)
	{
		new = stack_new(*array++);
		if (!new)
		{
			free_stack_or_data(&stack, data);
			return (NULL);
		}
		new->alg_data = data;
		stack_add_back(&stack, new);
	}
	return (stack);
}
