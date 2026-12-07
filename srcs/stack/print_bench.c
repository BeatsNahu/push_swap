/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_bench.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alluther <alluther@student.42barcelon      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 20:01:49 by alluther          #+#    #+#             */
/*   Updated: 2026/11/22 20:01:51 by alluther         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	print_adaptative_alg(float disorder)
{
	if (disorder < 0.2f)
		ft_putstr_fd("Algorithm: ADAPTATIVE / O(n)\n", 2);
	else if (disorder < 0.5f)
		ft_putstr_fd("Algorithm: ADAPTATIVE / O(n√n)\n", 2);
	else
		ft_putstr_fd("Algorithm: ADAPTATIVE / O(n log n)\n", 2);
}

static void	print_chaos(float n)
{
	int	cent;

	if (n < 0)
	{
		write(2, "-", 1);
		n = -n;
	}
	cent = n * 10000 + 0.5f;
	if (cent / 100 < 10)
		write(2, "0", 1);
	ft_putnbr_fd(cent / 100, 2);
	write(2, ".", 1);
	ft_putnbr_fd(cent / 10 % 10, 2);
	ft_putnbr_fd(cent % 10, 2);
	write(2, " %\n", 3);
}

static void	print_op(char *name, int count)
{
	ft_putstr_fd(name, 2);
	ft_putstr_fd(" : ", 2);
	ft_putnbr_fd(count, 2);
	ft_putstr_fd("\n", 2);
}

static void	print_moves(t_stack *stack)
{
	int	total;

	print_op("sa", stack->alg_data->sa);
	print_op("sb", stack->alg_data->sb);
	print_op("ss", stack->alg_data->ss);
	print_op("pa", stack->alg_data->pa);
	print_op("pb", stack->alg_data->pb);
	print_op("ra", stack->alg_data->ra);
	print_op("rb", stack->alg_data->rb);
	print_op("rr", stack->alg_data->rr);
	print_op("rra", stack->alg_data->rra);
	print_op("rrb", stack->alg_data->rrb);
	print_op("rrr", stack->alg_data->rrr);
	total = stack->alg_data->sa + stack->alg_data->sb
		+ stack->alg_data->ss + stack->alg_data->pa
		+ stack->alg_data->pb + stack->alg_data->ra
		+ stack->alg_data->rb + stack->alg_data->rr
		+ stack->alg_data->rra + stack->alg_data->rrb
		+ stack->alg_data->rrr;
	print_op("Total", total);
}

void	print_bench(t_stack *stack)
{
	if (!stack || !stack->alg_data || stack->alg_data->bench_flag != TRUE)
		return ;
	if (stack->alg_data->algorithm == SIMPLE)
		ft_putstr_fd("Algorithm: SIMPLE / O(n2)\n", 2);
	else if (stack->alg_data->algorithm == MEDIUM)
		ft_putstr_fd("Algorithm: MEDIUM / O(n√n)\n", 2);
	else if (stack->alg_data->algorithm == COMPLEX)
		ft_putstr_fd("Algorithm: COMPLEX / O(n log n)\n", 2);
	else if (stack->alg_data->algorithm == ADAPTATIVE)
		print_adaptative_alg(stack->alg_data->disorder);
	ft_putstr_fd("Disorder: ", 2);
	print_chaos(stack->alg_data->disorder);
	print_moves(stack);
}
