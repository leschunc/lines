/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: leschunc <leschunc@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 06:32:25 by leschunc          #+#    #+#             */
/*   Updated: 2026/12/07 13:18:50 by leschunc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# include <stdbool.h>
# include <stdlib.h>
# include <unistd.h>

// this is a quasi trivial value
// the safety of the result is non trivial however
// do NOT modify
# define FREE_BUF 0x40000000

// another trivial value
// you should be able to pick another
# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 21
# endif

char	*get_next_line(int fd);
size_t	len(char *str, char c, bool bool_mode);
void	cpy(void *dest, void *src, size_t n);
char	*update(char *line, char *buf);
void	free_buf(char **buf);
char	*fill(char **buf_ptr, char *line, int fd);

#endif