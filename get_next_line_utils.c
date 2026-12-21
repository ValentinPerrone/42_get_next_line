/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vaperron <vaperron@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/13 17:26:08 by vaperron          #+#    #+#             */
/*   Updated: 2026/12/21 22:51:50 by vaperron         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

int	nl_check(char *buf, char *leftover)
{
	int	i[2];
	int	nl_chk; 

	ft_bzero(i, 2 * sizeof(int));
	nl_chk = 0;
	if (!buf)
		return(1);
	while (buf[i[0]])
	{
		if (buf[i[0]] == '\n')
			nl_chk = 1;
		if (nl_chk ==1)
			break;
		i[0]++;
	}
	i[0]++;
	ft_bzero(leftover, BUFFER_SIZE);
	while (nl_chk == 1 && buf[i[0]])
	{
		leftover[i[1]] = buf[i[0]];
		buf[i[0]] = '\0';
		i[1]++;
		i[0]++;
	}
	if(nl_chk == 1)
		return(1);
	return (0);
}

size_t	ft_strlcpy(char *dst, const char *src, size_t size)
{
	size_t	i;

	i = 0;
	while (src[i] && i < size)
	{
		dst[i] = src[i];
		i++;
	}
	if (i >= size)
		i--;
	if (size != 0)
		dst[i] = '\0';
	return (ft_strlen(src));
}

size_t	ft_strlen(const char *s)
{
	size_t	i;

	i = 0;
	if (!s)
		return (0);
	while (s[i])
		i++;
	return (i);
}

void	ft_bzero(void *s, size_t n)
{
	size_t			i;
	unsigned char	*c;

	i = 0;
	c = s;
	while (i < n)
	{
		c[i] = '\0';
		i++;
	}
}