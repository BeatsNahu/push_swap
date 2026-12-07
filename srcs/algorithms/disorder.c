/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   disorder.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alopez-t <alopez-t@student.42barcelona.co  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 19:26:33 by alopez-t          #+#    #+#             */
/*   Updated: 2026/11/18 19:50:00 by alopez-t         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

float	compute_disorder(t_stack **a)
{
	t_stack	*node_i;
	t_stack	*node_j;
	t_stack	*limit;
	int		mistakes;
	int		total_pairs;

	if (!a || !*a || (*a)->next == *a)
		return (0.0f);
	mistakes = 0;
	total_pairs = 0;
	node_i = (*a);
	limit = (*a)->previous;
	while (node_i != limit)
	{
		node_j = node_i->next;
		while (node_j != *a)
		{
			total_pairs++;
			if (node_i->value > node_j->value)
				mistakes++;
			node_j = node_j->next;
		}
		node_i = node_i->next;
	}
	return ((float)mistakes / total_pairs);
}
