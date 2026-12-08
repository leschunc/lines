/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: leschunc <leschunc@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 06:32:25 by leschunc          #+#    #+#             */
/*   Updated: 2026/12/07 13:19:10 by leschunc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_BONUS_H
# define GET_NEXT_LINE_BONUS_H

# include <stdbool.h>
# include <stdlib.h>
# include <unistd.h>

// this is not a trivial value
// if you are evaluating, please ask about it
# define P_FD_MAX 20

# define FD_MAX P_FD_MAX
// # define FD_MAX 1024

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
void	cpy(void *dest, void *src, size_t n);
char	*update(char *line, char *buf);
void	free_buf(char **buf);
char	*fill(char **buf_ptr, char *line, int fd);
size_t	len(char *str, char c, bool b_mode);

#endif