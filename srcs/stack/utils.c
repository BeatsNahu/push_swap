/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alluther <alluther@student.42barcelona.co> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/17 12:25:44 by alluther          #+#    #+#             */
/*   Updated: 2026/11/19 14:59:33 by alluther         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	ft_strcmp(char *s1, char *s2)
{
	while ((*s1 == *s2) && (*s1 && *s2))
	{
		s1++;
		s2++;
	}
	return (*s1 - *s2);
}

int	*check_repeated_numbers(int len, int *nbr_array)
{
	int	i;
	int	j;

	i = 0;
	while (i < len)
	{
		j = i + 1;
		while (j < len)
		{
			if (nbr_array[i] == nbr_array[j])
				return (free(nbr_array), NULL);
			j++;
		}
		i++;
	}
	return (nbr_array);
}

int	ft_sqrt(int n)
{
	long	i;

	i = 0;
	while (i * i <= (long)n)
		i++;
	return ((int)(i - 1));
}

int	stack_size(t_stack *stack)
{
	t_stack	*head;
	int		size;

	if (!stack)
		return (0);
	head = stack;
	size = 0;
	while (head->next != stack)
	{
		size++;
		head = head->next;
	}
	size++;
	return (size);
}

/* Testing functions

#include <stdio.h>

void	print_stack(t_stack *stack)
{
	t_stack	*head;
	int		i;

	if (!stack)
		return ;
	i = 1;
	head = stack;
	while (stack->next != head)
	{
		printf("Nodo nº %i, Valor =  %d, Indice = %d\n",
		i, stack->value, stack->index);
		if (stack->alg_data->stack_len)
			printf("Stack Lenght from algorithm data %i\n",
			stack->alg_data->stack_len);
		if (stack->alg_data->bench_flag)
			printf("Bench flag from algorithm data %i\n",
			stack->alg_data->bench_flag);
		if (stack->alg_data->algorithm)
			printf("Algorithm from algorithm data %i\n",
		 stack->alg_data->algorithm);
		printf("Disorder from algorithm data %f\n", stack->alg_data->disorder);
		stack = stack->next;
		i++;
	}
	printf("Nodo nº %i, Valor =  %i, Indice = %i\n", i,
	sstack->value, stack->index);
}
*/
