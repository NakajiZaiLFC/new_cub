/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoi.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msawada <msawada@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/19 12:30:50 by msawada           #+#    #+#             */
/*   Updated: 2025/07/10 16:53:07 by msawada        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	change_num(const char *nptr, int sign)
{
	long	num;

	num = 0;
	while (*nptr >= '0' && *nptr <= '9')
	{
		if ((num >= LONG_MAX / 10 && *nptr >= '7' && sign == 1)
			|| (num > LONG_MAX / 10 && sign == 1))
			return ((int)LONG_MAX);
		else if ((num >= LONG_MAX / 10 && *nptr >= '8' && sign == -1)
			|| (num > LONG_MAX / 10 && sign == -1))
			return ((int)LONG_MIN);
		num *= 10;
		num += *nptr - '0';
		nptr++;
	}
	return ((int)(num * sign));
}

int	ft_atoi(const char *nptr)
{
	int	sign;

	sign = 1;
	while (*nptr == '\t' || *nptr == '\n' || *nptr == '\v' || *nptr == '\f'
		|| *nptr == '\r' || *nptr == ' ')
	{
		nptr++;
	}
	if (*nptr == '-' || *nptr == '+')
	{
		if (*nptr == '-')
			sign *= -1;
		nptr++;
	}
	if (*nptr >= '0' && *nptr <= '9')
		return (change_num(nptr, sign));
	return (0);
}
