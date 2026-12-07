/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoi_hardened.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alluther <alluther@student.42barcelona.com>+#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/03 11:00:11 by aluther           #+#    #+#             */
/*   Updated: 2026/11/15 10:31:32 by alluther         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	check_sign(const char *str, int *i, long long *sign)
{
	if (str[*i] == '-' || str[*i] == '+')
	{
		if (str[*i] == '-')
			*sign = -1;
		(*i)++;
	}
	if (str[*i] < '0' || str[*i] > '9')
		return (0);
	return (1);
}

int	ft_atoi_ok(const char *str, int *ok)
{
	int			i;
	long long	sign;
	long long	result;

	sign = 1;
	result = 0;
	i = spacer(str, 0);
	if (!check_sign(str, &i, &sign))
		return (*ok = ERROR, 0);
	while (str[i] >= '0' && str[i] <= '9')
	{
		result = result * 10 + (str[i] - '0');
		if ((sign * result) > 2147483647LL || (sign * result) < -2147483648LL)
			return (*ok = ERROR, 0);
		i++;
	}
	if (str[spacer(str, i)] != '\0')
		return (*ok = ERROR, 0);
	return ((int)(result * sign));
}
