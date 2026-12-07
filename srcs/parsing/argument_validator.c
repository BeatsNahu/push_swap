/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   argument_validator.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alluther <alluther@student.42barcelona.com>+#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/15 09:31:41 by alluther          #+#    #+#             */
/*   Updated: 2026/11/15 11:03:50 by alluther         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
	Argument validator necesita obligatoriamente haber eliminado previamente
	espacios basura etc. En principio por como funcionan los argv en el formato
	de entrada no deberiamos tener una cantidad extrema de espacios basura.

	Aunque hay un caso en el que sí podría darse el caso
	./push_swap "        --complex 			" "          2333       " "   -433 "

	Necesitamos en este caso si o si suponer que en los argumentos hemos de tener
	espacios basura. La preocupación debería venir de los flags, ya que los
	numéricos son gestionados automáticamente por el atoi. Es posible que el
	atoi NO deba detectar valores tipo -42abcd, pero aún no lo tengo claro. Es
	fácilmente comprobable creo.
	Para poder hacer una validacion de argumentos, necesito comprobar
	1, que no tengamos o sí tengamos --algoritmo --bench
	2, que todos los numeros sean válidos y no se repitan. No recuerdo si ha de
	validar numeros como -42aa, donde atoi normal sí funcionaria pero no aquí.
	Para poder hacer estas validaciones, y no tener que estar comprobando o
	creando nodos con informacion que crear y devolver, utilizaré puramente una
	devolución de int.
	Tenemos caso de sólo --algoritmo, caso de sólo --bench y caso de --algoritmo
	y --bench. Tenemos 4 algoritmos
	--simple
	--medium 2
	--complex 3
	--adaptative 4
	--bench 5

	podria utilizar la misma logica que chmod, utilizando binarios, lo que en vez
	de 3 usamos 4 bloques.
	Primer bloque será si tenemos becnhmark o no, representado con b
	segundo bloque si tenemos adaptative
	tercer bloque complex
	cuarto bloque medium
	quinto bloque si tenemos simple
	Solo tenemos 10 casos validos:
	----s	---m-	--c--	-a---	-----
	b---s	b--m-	b-c--	ba---	b----
	Estos casos equivalen, por orden, a los numeros
	1	2	4	8	0
	17	18	20	24	16
	Cualquier otro posible caso tiene que dar error en los argumentos.
	Para evaliar los argumentos, primero:
	compruebo si av[1] tiene --
	comrpuebo si después hay el texto exacto valido
	una vez vea el texto exacto válido, sumo su valor

	repito para comprobar si existe a continuación un segundo argumento con --

	A continuación, comprueba todos los números y que sean válidos y sin
	repeticiones. En caso de que no encuentre ningún fallo en los argumentos,
	devolverá únicamente el valor de la combinación de las flags. Si encuentra
	que la combinación de flags es errónea, devolverá -1,
	si encuentra un fallo en los argumentos devolverá -2,
	si encuentra un fallo tanto en los argumentos como en las flags, devolverá -3
*/

#include "push_swap.h"

static int	select_flags(char *av)
{
	if (ft_strcmp(av, "--bench") == 0)
		return (16);
	else if (ft_strcmp(av, "--simple") == 0)
		return (1);
	else if (ft_strcmp(av, "--medium") == 0)
		return (2);
	else if (ft_strcmp(av, "--complex") == 0)
		return (4);
	else if (ft_strcmp(av, "--adaptative") == 0
		|| ft_strcmp(av, "--adaptive") == 0)
		return (8);
	else
		return (-100);
}

int	flags_validator(char **av)
{
	int	flags_case;

	flags_case = 0;
	trim_spaces(av + 1);
	if (av[1] && ft_strncmp(av[1], "--", 2) == 0)
		flags_case += select_flags(av[1]);
	if (av[2] && ft_strncmp(av[2], "--", 2) == 0)
		flags_case += select_flags(av[2]);
	return (flags_case);
}

int	calculate_flag_index(int flags)
{
	if (flags == 0)
		return (0);
	if (flags == 1 || flags == 2 || flags == 4 || flags == 8 || flags == 16)
		return (1);
	if (flags == 17 || flags == 18 || flags == 20 || flags == 24)
		return (2);
	else
		return (ERROR);
}

static int	*check_numbers_fill_array(char **av, int *nbr_array)
{
	int	ok;
	int	nbr;
	int	*head;

	head = nbr_array;
	while (*av)
	{
		if (!**av)
			return (free(head), NULL);
		ok = 0;
		nbr = ft_atoi_ok(*av, &ok);
		if (ok != ERROR)
		{
			*nbr_array = nbr;
			av++;
			nbr_array++;
		}
		else
			return (free(head), NULL);
	}
	return (head);
}

int	*imput_stack_process(int ac, char **av, int flags)
{
	int	*nbr_array;
	int	flag_index;

	if (ac == 1)
		return (NULL);
	flag_index = calculate_flag_index(flags);
	if (flag_index == ERROR || ac - 1 - flag_index <= 0)
		return (NULL);
	nbr_array = malloc(sizeof(int) * (ac - 1 - flag_index));
	if (!nbr_array)
		return (NULL);
	av += (1 + flag_index);
	nbr_array = check_numbers_fill_array(av, nbr_array);
	return (nbr_array);
}
