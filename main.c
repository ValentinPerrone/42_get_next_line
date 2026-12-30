/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vaperron <vaperron@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 17:29:43 by vaperron          #+#    #+#             */
/*   Updated: 2026/12/30 04:35:58 by vaperron         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>

int	main(void)
{
	int		fd;
	char	*line;
	int		i;

	fd = open(".gnltester/files/41_with_nl", O_RDWR);
	i = 0;
	printf("start\n");
	while (i < 3)
	{
		line = get_next_line(fd);
		if (line == NULL)
			printf("NULL\n");
		else
			printf("%s", line);
		i++;
	}
	printf("finish\n");
	close(fd);
	return (0);
}
