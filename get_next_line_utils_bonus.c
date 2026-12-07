/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: leschunc <leschunc@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 06:32:28 by leschunc          #+#    #+#             */
/*   Updated: 2026/12/07 13:17:06 by leschunc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

size_t	len(char *str, char c, bool b_mode)
{
	size_t	i;

	i = 0;
	if (!str)
		return (i);
	while (str[i])
	{
		if (str[i] == c)
			return (i + 1);
		i++;
	}
	if (b_mode)
		return (false);
	return (i);
}

void	cpy(void *dest, void *src, size_t n)
{
	char	*src_p;
	char	*dest_p;
	size_t	i;

	src_p = src;
	dest_p = dest;
	i = 0;
	if (!src || !dest)
		return ;
	while (i < n)
	{
		dest_p[i] = src_p[i];
		i++;
	}
}

// frees line and shifts buf left from next line
char	*update(char *line, char *buf)
{
	char	*res;
	size_t	line_s;
	size_t	buf_s;

	line_s = len_chr(line, '\n');
	buf_s = len(buf, '\n', 0);
	res = malloc(line_s + buf_s + 1);
	if (!res)
		return (res);
	cpy(res, line, line_s);
	cpy(res + line_s, buf, buf_s);
	res[line_s + buf_s] = 0;
	free(line);
	cpy(buf, buf + len(buf, '\n', 0), len(buf + len(buf, '\n', 0), 0, 0) + 1);
	return (res);
}

void	free_buf(char **buf)
{
	if (*buf)
	{
		free(*buf);
		*buf = NULL;
	}
}

char	*fill(char **buf_ptr, char *line, int fd)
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
		if (len(line, '\n', 1))
			return (line);
	}
}
