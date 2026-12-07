/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: leschunc <leschunc@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 06:32:28 by leschunc          #+#    #+#             */
/*   Updated: 2026/12/07 06:32:29 by leschunc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

size_t	len_chr(char *str, char c)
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
	buf_s = len_chr(buf, '\n');
	res = malloc(line_s + buf_s + 1);
	if (!res)
		return (res);
	cpy(res, line, line_s);
	cpy(res + line_s, buf, buf_s);
	res[line_s + buf_s] = 0;
	free(line);
	cpy(buf, buf + len_chr(buf, '\n'), len_chr(buf + len_chr(buf, '\n'), 0)
		+ 1);
	return (res);
}

bool	has_nl(char *str)
{
	size_t	i;

	i = 0;
	while (str[i])
	{
		if (str[i] == '\n')
			return (true);
		i++;
	}
	return (false);
}

void	free_buf(char **buf)
{
	if (*buf)
	{
		free(*buf);
		*buf = NULL;
	}
}
