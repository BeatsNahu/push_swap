/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   adaptative.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alluther <alluther@student.42barcelona.co> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 14:59:48 by alluther          #+#    #+#             */
/*   Updated: 2026/11/22 18:34:32 by alopez-t         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	sort_adaptative(t_stack **a, t_stack **b)
{
	int		size;
	float	disorder;

	if (!a || !*a)
		return ;
	size = stack_size(*a);
	if (size <= 1)
		return ;
	if (size == 2)
	{
		if ((*a)->index > (*a)->next->index)
			sa(a);
		return ;
	}
	if (size == 3)
		return (sort_three(a));
	if (size <= 5)
		return (sort_simple(a, b));
	disorder = (*a)->alg_data->disorder;
	if (disorder < 0.2f)
		sort_simple(a, b);
	else if (disorder < 0.5f)
		sort_medium(a, b);
	else
		sort_complex(a, b);
}
