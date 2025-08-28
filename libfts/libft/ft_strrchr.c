/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strrchr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msawada <msawada@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/17 17:51:46 by msawada           #+#    #+#             */
/*   Updated: 2025/07/10 12:44:51 by msawada        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strrchr(const char *s, int c)
{
	unsigned char	*last_p;

	last_p = NULL;
	while (*s)
	{
		if (*s == (unsigned char)c)
			last_p = (unsigned char *)s;
		s++;
	}
	if ((*s == (unsigned char)c))
		last_p = (unsigned char *)s;
	return ((char *)last_p);
}
