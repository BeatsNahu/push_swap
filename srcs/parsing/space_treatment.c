/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   general_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alluther <alluther@student.42barcelona.com>+#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/15 10:09:07 by alluther          #+#    #+#             */
/*   Updated: 2026/11/15 10:09:47 by alluther         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/* Desde la dirección en memoria dada, mientras encuentre espacios
basura de cualquier tipo, se los saltará. Devolverá el valor de i incrementado
para trabajar a partir de donde no hay espacios basura. */
int	spacer(const char *str, int i)
{
	while (str[i] == ' ' || str[i] == '\t' || str[i] == '\n'
		|| str[i] == '\v' || str[i] == '\f' || str[i] == '\r')
		i++;
	return (i);
}

/* Desde la dirección en memoria dada, mientras encuentre espacios
basura de cualquier tipo, aumentará el puntero saltándoselos. Modifica
directamente la dirección en memoria dada. */
void	p_front_space_remover(char **str)
{
	while (**str == ' ' || **str == '\t' || **str == '\n'
		|| **str == '\v' || **str == '\f' || **str == '\r')
		(*str)++;
}

/* Desde la dirección en memoria dada, avanza hasta el final de la
string. Desde ahí, comienza a rellenar todos los espacios que se
encuentra con cualquier caracter que no sea espacio o el comienzo
de la string. De esta forma se eliminan todos los espacios basura
de los argumentos. */
void	p_back_space_remover(char **str)
{
	char	*tmp;

	if (!*str)
		return ;
	tmp = *str;
	while (**str != '\0')
		(*str)++;
	(*str)--;
	while (*str >= tmp && (**str == ' ' || **str == '\t' || **str == '\n'
			|| **str == '\v' || **str == '\f' || **str == '\r'))
	{
		**str = '\0';
		(*str)--;
	}
	*str = tmp;
}

/* Elimina todos los espacios por delante y por detrás. Respeta
 * los del medio. Actua directamente sobre un array de strings.
 * Pensado para actuar sobre los argumentos de entrada del main.
  */
void	trim_spaces(char **av)
{
	while (*av)
	{
		p_front_space_remover(av);
		p_back_space_remover(av);
		av++;
	}
}
