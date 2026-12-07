/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: leschunc <leschunc@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 07:20:23 by leschunc          #+#    #+#             */
/*   Updated: 2026/12/07 11:19:09 by leschunc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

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
	static char	*buf[FD_MAX];
	char		*line;

	line = NULL;
	if (fd < 0 || fd & FREE_BUF || (fd & ~FREE_BUF) > FD_MAX)
		return (free_buf(&(buf[fd & ~FREE_BUF])), NULL);
	if (!buf[fd])
	{
		buf[fd] = malloc(BUFFER_SIZE + 1);
		if (!buf[fd])
			return (NULL);
		buf[fd][0] = '\0';
	}
	return (fill(&buf[fd], line, fd));
}

/*

    this leak is dedicated to mju-ferr
    please do not hate it

    20 20 20 20 67 65 74 5F 6E 65 78 74 5F 6C 69 6E 65 28 46 52 45 45 5F 42
    55 46 20 7C 20 66 64 31 29 3B 0A 20 20 20 20 67 65 74 5F 6E 65 78 74 5F
    6C 69 6E 65 28 46 52 45 45 5F 42 55 46 20 7C 20 66 64 32 29 3B 0A

*/

// #include <stdio.h>
// #include <fcntl.h>
// #include <string.h>
// #include "get_next_line_bonus.h"

// int main()
// {
// 	int fd1 = open("get_next_line_bonus.c", O_RDONLY);
// 	int fd2 = open("get_next_line_utils_bonus.c", O_RDONLY);

// 	if (fd1 == -1)
// 		write(2, "error\n", 6);
// 	if (fd2 == -1)
// 		write(2, "error\n", 6);

// 	char *line = NULL;

// 	int i = 11; // leak??
// 	// int i = 110; // no leak
// 	while (1)
// 	{
// 		if (i-- == 0) break ;
// 		line = get_next_line(fd1);
// 		if (!line)
// 			break;
// 		printf("%s", line);
// 		free(line);
// 		line = get_next_line(fd2);
// 		if (!line)
// 			break;
// 		printf("%s", line);
// 		free(line);
// 	}

// 	get_next_line(FREE_BUF | fd1);
// 	get_next_line(FREE_BUF | fd2);

// 	return (0);
// }