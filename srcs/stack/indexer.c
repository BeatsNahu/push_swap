/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   indexer.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alluther <alluther@student.42barcelona.co> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 11:14:54 by alluther          #+#    #+#             */
/*   Updated: 2026/11/19 13:19:41 by alluther         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/* Recorre todo el stack e inicializa los indices a -1 */
static void	index_init(t_stack **stack)
{
	t_stack	*tmp;

	if (!stack || !*stack)
	{
		ft_printf("Error en index_stack\n");
		return ;
	}
	tmp = *stack;
	while (tmp->next != *stack)
	{
		tmp->index = -1;
		tmp = tmp->next;
	}
	tmp->index = -1;
}

/* Esta función recorre el stack y guarda la direccione en
 * memoria del nodo con el valor más pequeño que NO tenga ya
 * un índice. Si todos los nodos están indexados, devolverá NULL
  */
static t_stack	*find_lowest_unindexed(t_stack *stack)
{
	t_stack	*tmp;
	t_stack	*lowest;

	if (!stack)
	{
		ft_printf("Error en find_lowest_unindexed\n");
		return (NULL);
	}
	lowest = NULL;
	tmp = stack;
	while (tmp->next != stack)
	{
		if (tmp->index == -1 && (!lowest || tmp->value < lowest->value))
			lowest = tmp;
		tmp = tmp->next;
	}
	if (tmp->index == -1 && (!lowest || tmp->value < lowest->value))
		lowest = tmp;
	return (lowest);
}

/* Necesita la dirección en memoria del stack a asignar. Recorre el
 * stack hasta encontrar el nodo, y le assigna el índice correspondiente.
 * Tiene memoria, por lo que asigna un i incremental entre llamadas.
  */
static void	assign_index(t_stack *dest, t_stack **stack)
{
	static int	i;

	while (*stack != dest)
		(*stack) = (*stack)->next;
	(*stack)->index = i;
	i++;
}

/* Recorre el stack, inicializa todos los indices a -1, y va asignandoles los
 * indices correspondientes a cada nodo. Depende de la funcion
 * find_lowest_unindexer para encontrar entre cada llamada del bucle
 * el siguiente nodo. Utiliza assign_index para asignarle el indice.
 */
void	indexer(t_stack **stack)
{
	t_stack	*head;
	t_stack	*lowest;

	if (!stack || !*stack)
	{
		ft_printf("Error detectado en indexer\n");
		return ;
	}
	head = *stack;
	index_init(stack);
	lowest = find_lowest_unindexed(*stack);
	while (lowest != NULL)
	{
		assign_index(lowest, stack);
		lowest = find_lowest_unindexed(*stack);
	}
	*stack = head;
}
