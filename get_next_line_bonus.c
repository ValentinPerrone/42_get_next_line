/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vaperron <vaperron@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/13 17:26:06 by vaperron          #+#    #+#             */
/*   Updated: 2026/12/30 04:30:10 by vaperron         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

char	*get_next_line(int fd)
{
	static char	*leftover[1024];
	char		*str;
	size_t		siz;
	ssize_t		fs;

	if (fd < 0 || BUFFER_SIZE <= 0 || fd >= 1024)
		return (NULL);
	siz = ft_strlen(leftover[fd]);
	str = malloc(BUFFER_SIZE + siz + 1);
	if (!str)
		return (NULL);
	str[0] = '\0';
	if (siz != 0)
	{
		ft_strlcpy(str, leftover[fd], (siz + 1));
		ft_bzero(leftover[fd], siz + 1);
	}
	fs = read(fd, str + siz, BUFFER_SIZE);
	if (fs <= 0 && siz == 0)
		return (free (str), NULL);
	str[fs + siz] = '\0';
	return (loop1(str, fd, fs, &leftover[fd]));
}

char	*loop1(char *str, int fd, ssize_t fs, char **leftover)
{
	char	*temp;

	while (nl_check(str, leftover) != 1 && fs == BUFFER_SIZE)
	{
		temp = malloc(ft_strlen(str) + 1);
		if (!temp)
			return (free (temp), NULL);
		ft_strlcpy(temp, str, ft_strlen(str));
		free(str);
		str = malloc(ft_strlen(temp) + BUFFER_SIZE + 1);
		if (!str)
			return (free (temp), NULL);
		ft_strlcpy(str, temp, ft_strlen(temp));
		fs = read(fd, &str[ft_strlen(temp)], BUFFER_SIZE);
		str[(ft_strlen(temp) + fs)] = '\0';
		free(temp);
	}
	if (fs < 0)
		return (free (str), NULL);
	return (str);
}

int	nl_check(char *str, char **leftover)
{
	int		i[2];
	char	*str_cpy;

	ft_bzero(i, 2 * sizeof(int));
	if (!str)
		return (1);
	str_cpy = ft_strchr(str, '\n');
	while (str_cpy != NULL && str_cpy[i[0]])
		i[0]++;
	leftover_alloc(leftover, i[0]);
	if (i[0] > 0 && !*leftover)
		return (0);
	if (str_cpy != NULL && *str_cpy == '\n')
	{
		str_cpy++;
		while (i[1] < i[0])
		{
			(*leftover)[i[1]] = str_cpy[i[1]];
			str[str_cpy - str] = '\0';
			i[1]++;
		}
		return (1);
	}
	return (0);
}

void	leftover_alloc(char **leftover, int i)
{
	if (!leftover)
		return ;
	free(*leftover);
	*leftover = NULL;
	if (i > 0)
	{
		*leftover = malloc(i + 1);
		if (*leftover)
			(*leftover)[0] = '\0';
	}
}

char	*ft_strchr(const char *s, int c)
{
	char	character;
	char	*s_cpy;

	character = (char)c;
	s_cpy = (char *)s;
	while (*s_cpy && *s_cpy != character)
		s_cpy++;
	if (*s_cpy == character)
		return ((char *)s_cpy);
	return (NULL);
}
