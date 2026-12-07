/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: leschunc <leschunc@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 06:32:25 by leschunc          #+#    #+#             */
/*   Updated: 2026/12/07 06:40:48 by leschunc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# include <stdbool.h>
# include <stdlib.h>
# include <unistd.h>

// this is a trivial value
// the safety of the result is non trivial however
// do NOT modify
# define FREE_BUF 0x4000000

// another trivial value
// you should be able to pick another
# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 21
# endif

char	*get_next_line(int fd);
size_t	len_chr(char *str, char c);
void	cpy(void *dest, void *src, size_t n);
char	*update(char *line, char *buf);
bool	has_nl(char *str);
void	free_buf(char **buf);

#endif