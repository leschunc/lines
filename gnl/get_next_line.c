/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: leschunc <leschunc@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 06:32:21 by leschunc          #+#    #+#             */
/*   Updated: 2026/12/07 07:15:03 by leschunc         ###   ########.fr       */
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
			if (r_size == 0)
				return (free_buf(buf_ptr), line);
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
