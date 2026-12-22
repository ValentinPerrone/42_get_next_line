/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vaperron <vaperron@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/13 17:26:06 by vaperron          #+#    #+#             */
/*   Updated: 2026/12/22 00:51:54 by vaperron         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"


char	*get_next_line(int fd)
{
	static char	leftover[1024][BUFFER_SIZE + 1];
	char	*buf;
	size_t	siz;
	ssize_t	fs;

	if (fd < 0 || BUFFER_SIZE <= 0 || fd > 1024)
		return (NULL);
	siz = ft_strlen(leftover[fd]);
	buf = malloc(BUFFER_SIZE + siz + 1);
	if (!buf)
		return (NULL);
	buf[0] = '\0';
	if(siz != 0)
	{
		ft_strlcpy(buf, leftover[fd], (siz + 1));
		ft_bzero(leftover[fd], siz + 1);
	}
	fs = read(fd, buf + siz, BUFFER_SIZE);
	if(siz == 0 && fs <=0)
	{
		free(buf);
		return (NULL);
	}
	buf[fs + siz] = '\0';
	return (loop1(buf, fd, fs, leftover[fd]));
}

char	*loop1(char *buf, int fd, ssize_t fs, char *leftover)
{
	char	*temp;

	while(nl_check(buf, leftover) != 1)
	{
		if (fs != BUFFER_SIZE)
			break;
		temp = malloc(ft_strlen(buf) + 1);
		ft_strlcpy(temp, buf, ft_strlen(buf) + 1);
		free(buf);
		buf = malloc(ft_strlen(temp) + BUFFER_SIZE + 1);
		if (!buf)
		{
			free(temp);
			return(NULL);
		}
		ft_strlcpy(buf, temp, ft_strlen(temp) + 1);
		fs = read(fd, &buf[ft_strlen(temp)], BUFFER_SIZE);
			buf[(ft_strlen(temp) + fs)] = '\0';
		free(temp);
	}
	if(fs < 0)
	{
		free(buf);
		return(NULL);
	}
	return(buf);
}