/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_calloc.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msawada <msawada@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/19 12:36:18 by msawada           #+#    #+#             */
/*   Updated: 2025/07/10 12:43:24 by msawada        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_calloc(size_t count, size_t size)
{
	void	*p;
	size_t	i;

	i = 0;
	if (count != 0 && size != 0 && SIZE_MAX / count < size)
		return (NULL);
	else if (size == SIZE_MAX)
		return (NULL);
	if (count == 0 || size == 0)
		i = 1;
	else
		i = count * size;
	p = (void *) malloc(i);
	if (p == NULL)
		return (NULL);
	ft_memset(p, 0, i);
	return (p);
}
