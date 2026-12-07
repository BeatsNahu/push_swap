/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alluther <alluther@student.42barcelona.co> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 09:20:34 by alluther          #+#    #+#             */
/*   Updated: 2026/11/23 00:12:04 by alluther         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/* ALGORITMO INTERMEDIO, ORDENACIÓN INDEXADA MEDIANTE BLOQUES DE sqrt(n) TAMAÑO
	Para hacer este algoritmo, hemos de dividir el stack ensqrt(n) bloques.
	También hemos de indexar si o si todos lo numeros de 0 a n-1
		Primer push: Enviamos cualquier numero que esté en el primer bloque.
		Por ejemplo, si tenemos bloques de tamaño 4, el maximo es 3, asi que
		cualquiera entre 0 y 3.

		Segundo push: comprobamos el numero que queda arriba en a. Si es un
		numero que se encuentra entre 0 y el numero máximo del bloque hacemos
		push. Si no lo es, rotamos y comprobamos el siguiente.
		Da igual el orden, aqui solo nos interesa que esté en el bloque.

		Cuando el bloque se ha acabado, reiniciamos el bucle y buscamos
		cualquier numero del siguiente bloque. Repetimos hasta
		que hayamos enviado,desordenados pero agrupados en bloques,todos
		los numeros de stack_a a stack_b

		Una vez tenemos los bloques agrupados, buscamos el número más alto
		en stack_b y lo ponemos arriba para devolverlo al stack_a.Rotando
		la direccion en función de cuáles son los mínimos movimientos
		necesarios. Repetimos esto en bucle hasta que todos los números
		queden en el stack_a ordenados.
	*/

static void	push_to_bucket(t_stack **stack_a, t_stack **stack_b,
	t_medium *medium_data)
{
	if ((*stack_a)->index <= medium_data->current_max)
	{
		pb(stack_a, stack_b);
		medium_data->current_max++;
	}
	else
	{
		pb(stack_a, stack_b);
		if (stack_size(*stack_b) > 1)
			rb(stack_b);
		medium_data->current_max++;
	}
}

static void	rotate_to_max_idx(t_stack **stack_a, int max_idx)
{
	t_stack	*curr;
	int		pos;
	int		len;

	if (!stack_a || !*stack_a || !(*stack_a)->alg_data
		|| !(*stack_a)->alg_data->medium_data)
		return ;
	len = stack_size(*stack_a);
	curr = *stack_a;
	pos = 0;
	while (pos < len && curr->index > max_idx)
	{
		pos++;
		curr = curr->next;
	}
	if (pos == len)
		return ;
	if (pos <= len / 2)
		while (pos-- > 0)
			ra(stack_a);
	else
		while (pos++ < len)
			rra(stack_a);
}

static void	send_buckets(t_stack **stack_a, t_stack **stack_b, int bucket_size)
{
	t_medium	*medium_data;
	int			limit;

	if (!stack_a || !*stack_a || !stack_b || bucket_size <= 0)
		return ;
	medium_data = (*stack_a)->alg_data->medium_data;
	medium_data->bucket_size = bucket_size;
	medium_data->current_max = 0;
	while (*stack_a)
	{
		limit = medium_data->current_max + medium_data->bucket_size;
		if ((*stack_a)->index <= limit)
			push_to_bucket(stack_a, stack_b, medium_data);
		else
			rotate_to_max_idx(stack_a, limit);
	}
}

static int	get_max_pos(t_stack *stack)
{
	t_stack	*curr;
	int		max_idx;
	int		pos;
	int		max_pos;

	curr = stack;
	max_idx = curr->index;
	pos = 0;
	max_pos = 0;
	while (1)
	{
		if (curr->index > max_idx)
		{
			max_idx = curr->index;
			max_pos = pos;
		}
		curr = curr->next;
		pos++;
		if (curr == stack)
			break ;
	}
	return (max_pos);
}

void	sort_medium(t_stack **stack_a, t_stack **stack_b)
{
	int	buckets_size;
	int	pos;

	if (!stack_a || !*stack_a)
		return ;
	if (!(*stack_a)->alg_data->medium_data)
	{
		(*stack_a)->alg_data->medium_data = malloc(sizeof(t_medium));
		if (!(*stack_a)->alg_data->medium_data)
			return ;
	}
	buckets_size = (ft_sqrt(stack_size(*stack_a)) * 3) / 2;
	send_buckets(stack_a, stack_b, buckets_size);
	while (stack_b && *stack_b)
	{
		pos = get_max_pos(*stack_b);
		if (pos <= stack_size(*stack_b) / 2)
			while (pos-- > 0)
				rb(stack_b);
		else
			while (stack_size(*stack_b) - pos++ > 0)
				rrb(stack_b);
		pa(stack_a, stack_b);
	}
}
