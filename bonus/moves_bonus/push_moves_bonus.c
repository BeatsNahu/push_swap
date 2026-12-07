/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_moves_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alopez-t <alopez-t@student.42barcelona.co  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 10:06:15 by alopez-t          #+#    #+#             */
/*   Updated: 2026/11/22 10:12:32 by alopez-t         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "checker.h"

static t_stack	*pop_node(t_stack **src)
{
	t_stack	*pushed_node;

	pushed_node = (*src);
	if (pushed_node->next == pushed_node)
		(*src) = NULL;
	else
	{
		pushed_node->next->previous = pushed_node->previous;
		pushed_node->previous->next = pushed_node->next;
		(*src) = pushed_node->next;
	}
	return (pushed_node);
}

static void	attach_node(t_stack **dst, t_stack *node)
{
	t_stack	*first_dst;

	if (!*dst)
	{
		(*dst) = node;
		(*dst)->next = node;
		(*dst)->previous = node;
	}
	else
	{
		first_dst = (*dst);
		node->next = first_dst;
		node->previous = first_dst->previous;
		first_dst->previous->next = node;
		first_dst->previous = node;
		(*dst) = node;
	}
}

static void	push(t_stack **src, t_stack **dst)
{
	t_stack	*node;

	node = pop_node(src);
	if (!node)
		return ;
	attach_node(dst, node);
}

void	pa_bonus(t_stack **a, t_stack **b)
{
	if (!b || !*b)
		return ;
	push(b, a);
}

void	pb_bonus(t_stack **a, t_stack **b)
{
	if (!a || !*a)
		return ;
	push(a, b);
}
