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
# include <sys/resource.h>

// this is the hard cap in this architecture
// there are no allowed functions to the number during runtime
// POSIX only dictactes minimum 20 or 16 FDS minimum historically
# define FD_MAX (1 << 20)

// frees all internal buffers, when usage is over
# define FREE_ALL (1 << 26)
// same as above but will return one last line
# define LAST_USE_ALL (1 << 25)

// will give another line and will free
# define LAST_LINE_FD (1 << 28)
// will free the internal buffer of given file descriptor
# define FREE_FD_BUF (1 << 27)

// realistic limits hardcaps
// reasoning: larger numbers require 
// more sofisticated multiplexing for performance
// one extra bit right of sign to avoid accidental frees
# define RIGHT_RIGHT_SIGN (1 << 29)
# define HARD_CAP_EXTRA (1 << 21)

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 80
# endif

char	*get_next_line(int fd);
void	cpy(void *dest, void *src, size_t n);
char	*update(char *line, char *buf);
void	free_buf(char **buf);
char	*fill(char **buf_ptr, char *line, int fd);
size_t	len(char *str, char c, bool b_mode);

#endif