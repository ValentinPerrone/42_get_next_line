/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vaperron <vaperron@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 17:29:43 by vaperron          #+#    #+#             */
/*   Updated: 2026/12/21 23:10:00 by vaperron         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>

int main(void) 
{
	int fd = open(".gnlTester/files/multiple_line_no_nl", O_RDWR);
	char *line;
	int i = 0;
//	char *line1;

//	line1 = "hola";
	printf("start\n");
	while (i < 6)
	{
		line = get_next_line(fd);
		if(line == NULL)
			printf("NULL\n");
		else
			printf("%s", line);
		i++;
	}
	printf("finish\n");
	close(fd);
	return (0);
}