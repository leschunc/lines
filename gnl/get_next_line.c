/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: leschunc <leschunc@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 06:32:21 by leschunc          #+#    #+#             */
/*   Updated: 2026/12/07 10:46:02 by leschunc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*fill(char **buf_ptr, char *line, int fd)
{
	ssize_t	r_size;
	char	*buf;

	buf = *buf_ptr;
	while (1)
	{
		if (!*buf)
		{
			r_size = read(fd, buf, BUFFER_SIZE);
			if (r_size == -1)
				return (free(line), free_buf(buf_ptr), NULL);
			buf[r_size] = 0;
			if (r_size < BUFFER_SIZE)
			{
				line = update(line, buf);
				return (free_buf(buf_ptr), line);
			}
		}
		line = update(line, buf);
		if (!line)
			return (free_buf(buf_ptr), NULL);
		if (has_nl(line))
			return (line);
	}
}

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
// #include <stdio.h>
// #include <fcntl.h>

// int main()
// {
//     int fd = open("main.c", O_RDONLY);
//     char *line;

//     int i = 10;
//     while (1)
//     {
//         if (i-- == 0) break ;
//         line = get_next_line(fd);
//         if (!line) break ;
//         printf("%s", line);
//         free(line);
//     }
//     return (0);
// }
