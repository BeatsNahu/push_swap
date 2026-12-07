/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_op.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alopez-t <alopez-t@student.42barcelona.co  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 12:01:23 by alopez-t          #+#    #+#             */
/*   Updated: 2026/11/22 12:35:00 by alopez-t         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "checker.h"

static const t_op	*get_ops(void)
{
	static const t_op	ops[] = {
	{"sa\n", sa_bonus},
	{"sb\n", sb_bonus},
	{"ss\n", ss_bonus},
	{"pa\n", pa_bonus},
	{"pb\n", pb_bonus},
	{"ra\n", ra_bonus},
	{"rb\n", rb_bonus},
	{"rr\n", rr_bonus},
	{"rra\n", rra_bonus},
	{"rrb\n", rrb_bonus},
	{"rrr\n", rrr_bonus},
	{NULL, NULL}
	};

	return (ops);
}

int	execute_op(char *line, t_stack **a, t_stack **b)
{
	const t_op	*ops;
	int			i;

	ops = get_ops();
	i = 0;
	while (ops[i].name)
	{
		if (ft_strcmp(ops[i].name, line) == 0)
		{
			ops[i].func(a, b);
			return (1);
		}
		i++;
	}
	return (0);
}
