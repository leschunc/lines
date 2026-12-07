/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: leschunc <leschunc@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 06:32:21 by leschunc          #+#    #+#             */
/*   Updated: 2026/12/07 12:19:28 by leschunc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*get_next_line(int fd)
{
	static char	*buf;
	char		*line;

	line = NULL;
	if (!buf)
	{
		buf = malloc(BUFFER_SIZE + 1);
		if (!buf)
			return (NULL);
		buf[0] = '\0';
	}
	if (fd == -1 || !buf || fd & FREE_BUF)
		return (free_buf(&buf), NULL);
	return (fill(&buf, line, fd));
}

// #include "get_next_line.h"
// #include <fcntl.h>
// #include <stdio.h>

// int main()
// {
//     int fd = open("main.c", O_RDONLY);

//     char *line;
//     int leak = 4;
//     while (1)
//     {
//         if (leak-- == 0) break ;
//         line = get_next_line(fd);
//         if (!line) break ;
//         printf("%s", line);
//         free(line);
//     }
    
//     return 0;
// }
