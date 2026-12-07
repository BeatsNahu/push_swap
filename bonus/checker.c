/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alopez-t <alopez-t@student.42barcelona.co  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 20:10:50 by alopez-t          #+#    #+#             */
/*   Updated: 2026/11/22 12:35:00 by alopez-t         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "checker.h"

static int	is_sorted(t_stack **a)
{
	if (!a || !*a)
		return (1);
	if (compute_disorder(a) == 0.0f)
		return (1);
	return (0);
}

static void	clean_error(t_stack **a, t_stack **b, char *line)
{
	free(line);
	free_stacks(a, b);
	ft_putstr_fd("Error\n", 2);
	exit(1);
}

static int	validator(int argc, char **argv, t_stack **a)
{
	int	*array;

	array = imput_stack_process(argc, argv, 0);
	if (!array)
		return (2);
	array = check_repeated_numbers(argc - 1, array);
	if (!array)
		return (2);
	*a = create_the_stack(argc - 1, array);
	free(array);
	if (!*a)
		return (2);
	return (0);
}

static void	process_instructions(t_stack **a, t_stack **b)
{
	char	*line;

	line = get_next_line(STDIN_FILENO);
	while (line != NULL)
	{
		if (!execute_op(line, a, b))
			clean_error(a, b, line);
		free(line);
		line = get_next_line(STDIN_FILENO);
	}
}

int	main(int argc, char **argv)
{
	t_stack	*stack_a;
	t_stack	*stack_b;

	if (argc < 2)
		return (0);
	stack_a = NULL;
	stack_b = NULL;
	if (validator(argc, argv, &stack_a) == 2)
		return (ft_putstr_fd("Error\n", 2), 1);
	process_instructions(&stack_a, &stack_b);
	if (is_sorted(&stack_a) && stack_b == NULL)
		ft_putstr_fd("OK\n", 1);
	else
		ft_putstr_fd("KO\n", 1);
	free_stacks(&stack_a, &stack_b);
	return (0);
}
