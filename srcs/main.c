/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alluther <alluther@student.42barcelona.com>+#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/19 18:06:27 by alluther          #+#    #+#             */
/*   Updated: 2026/11/22 18:40:43 by alopez-t         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	assign_data_parameters(int *flags, t_data **data)
{
	if (*flags >= 16)
	{
		(*data)->bench_flag = TRUE;
		*flags -= 16;
	}
	if (*flags == 1)
		(*data)->algorithm = SIMPLE;
	else if (*flags == 2)
	{
		(*data)->medium_data = malloc(sizeof(t_medium));
		(*data)->algorithm = MEDIUM;
	}
	else if (*flags == 4)
		(*data)->algorithm = COMPLEX;
	else if (*flags == 8 || *flags == 0)
	{
		(*data)->medium_data = malloc(sizeof(t_medium));
		(*data)->algorithm = ADAPTATIVE;
	}
}

static void	fill_data(int flags, t_stack **stack)
{
	t_data	*data;

	if (!stack || !*stack || !(*stack)->alg_data)
		return ;
	data = (*stack)->alg_data;
	data->disorder = compute_disorder(stack);
	data->medium_data = NULL;
	data->bench_flag = FALSE;
	assign_data_parameters(&flags, &data);
}

static void	sort_selector(t_stack **stack_a, t_stack **stack_b)
{
	if (!stack_a || !*stack_a)
		return ;
	if ((*stack_a)->alg_data->algorithm == SIMPLE)
		sort_simple(stack_a, stack_b);
	if ((*stack_a)->alg_data->algorithm == MEDIUM)
		sort_medium(stack_a, stack_b);
	if ((*stack_a)->alg_data->algorithm == COMPLEX)
		sort_complex(stack_a, stack_b);
	if ((*stack_a)->alg_data->algorithm == ADAPTATIVE)
		sort_adaptative(stack_a, stack_b);
}

static t_stack	*init_a(int ac, char **av, int flags)
{
	int		*array;
	t_stack	*stack_a;

	array = imput_stack_process(ac, av, flags);
	if (!array)
		return (NULL);
	array = check_repeated_numbers(ac - 1 - calculate_flag_index(flags), array);
	if (!array)
		return (NULL);
	stack_a = create_the_stack(ac - 1 - calculate_flag_index(flags), array);
	free(array);
	return (stack_a);
}

int	main(int ac, char **av)
{
	int		flags;
	t_stack	*stack_a;
	t_stack	*stack_b;

	if (ac < 2)
		return (0);
	flags = flags_validator(av);
	stack_a = init_a(ac, av, flags);
	if (!stack_a)
		return (ft_putstr_fd("Error\n", 2), 1);
	indexer(&stack_a);
	fill_data(flags, &stack_a);
	if (compute_disorder(&stack_a) == 0)
	{
		print_bench(stack_a);
		free_stack(&stack_a);
		return (0);
	}
	stack_b = NULL;
	sort_selector(&stack_a, &stack_b);
	print_bench(stack_a);
	free_stacks(&stack_a, &stack_b);
	return (0);
}
