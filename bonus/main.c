// #include "get_next_line_bonus.h"
// #include <dirent.h>
// #include <fcntl.h>
// #include <limits.h>
// #include <stdio.h>
// #include <stdlib.h>
// #include <string.h>
// #include <sys/select.h>
// #include <unistd.h>

// // pause between rounds so the loop does not spin the CPU
// # define ROUND_DELAY_US 1000

// // pause before walking again when there is nothing to read
// # define IDLE_DELAY_US 100000

// typedef struct s_src
// {
// 	int		fd;
// 	char	*path;
// }	t_src;

// static t_src	*g_src;
// static long		g_count;
// static long		g_cap;

// static int	input_ready(void)
// {
// 	fd_set			set;
// 	struct timeval	tv;

// 	FD_ZERO(&set);
// 	FD_SET(0, &set);
// 	tv.tv_sec = 0;
// 	tv.tv_usec = 0;
// 	return (select(1, &set, NULL, NULL, &tv) > 0);
// }

// // opens a file and keeps it open so all files can be read together
// static int	add_src(const char *path)
// {
// 	t_src	*tmp;
// 	long	new_cap;
// 	int		fd;

// 	if (g_count >= FD_MAX - 1)
// 		return (0);
// 	fd = open(path, O_RDONLY);
// 	if (fd < 0 || fd >= FD_MAX)
// 	{
// 		if (fd >= 0)
// 			close(fd);
// 		return (0);
// 	}
// 	if (g_count == g_cap)
// 	{
// 		new_cap = g_cap * 2;
// 		if (new_cap == 0)
// 			new_cap = 16;
// 		tmp = realloc(g_src, sizeof(t_src) * new_cap);
// 		if (!tmp)
// 			return (close(fd), 0);
// 		g_src = tmp;
// 		g_cap = new_cap;
// 	}
// 	g_src[g_count].fd = fd;
// 	g_src[g_count].path = strdup(path);
// 	if (!g_src[g_count].path)
// 		return (close(fd), 0);
// 	g_count++;
// 	return (1);
// }

// static void	walk(const char *dir)
// {
// 	DIR				*d;
// 	struct dirent	*ent;
// 	char			path[PATH_MAX];

// 	d = opendir(dir);
// 	if (d == NULL)
// 		return ;
// 	while ((ent = readdir(d)) != NULL)
// 	{
// 		if (ent->d_name[0] == '.' && (ent->d_name[1] == '\0'
// 			|| (ent->d_name[1] == '.' && ent->d_name[2] == '\0')))
// 			continue ;
// 		snprintf(path, sizeof(path), "%s/%s", dir, ent->d_name);
// 		if (ent->d_type == DT_DIR)
// 			walk(path);
// 		else if (ent->d_type == DT_REG)
// 			add_src(path);
// 	}
// 	closedir(d);
// }

// static void	close_src(t_src *src)
// {
// 	get_next_line(FREE_BUF | src->fd);
// 	close(src->fd);
// 	src->fd = -1;
// }

// // closes every file still open and frees the stored paths
// static void	free_all(void)
// {
// 	long	i;

// 	i = 0;
// 	while (i < g_count)
// 	{
// 		if (g_src[i].fd >= 0)
// 			close_src(&g_src[i]);
// 		free(g_src[i].path);
// 		g_src[i].path = NULL;
// 		i++;
// 	}
// 	g_count = 0;
// }

// // reads one line from every open file in turn, until all reach EOF
// // returns 1 if the user typed something
// static int	read_round_robin(void)
// {
// 	char	*line;
// 	long	i;
// 	long	open_count;

// 	open_count = g_count;
// 	while (open_count > 0)
// 	{
// 		i = 0;
// 		while (i < g_count)
// 		{
// 			if (g_src[i].fd >= 0)
// 			{
// 				if (input_ready())
// 					return (1);
// 				line = get_next_line(g_src[i].fd);
// 				if (!line || line[0] == '\0')
// 				{
// 					free(line);
// 					close_src(&g_src[i]);
// 					open_count--;
// 				}
// 				else
// 				{
// 					printf("%s: %s", g_src[i].path, line);
// 					if (line[strlen(line) - 1] != '\n')
// 						printf("\n");
// 					free(line);
// 				}
// 			}
// 			i++;
// 		}
// 		// if (open_count > 0)
// 		// 	usleep(ROUND_DELAY_US);
// 	}
// 	return (0);
// }

// int	main(int argc, char **argv)
// {
// 	const char	*root;

// 	root = argc > 1 ? argv[1] : ".";
// 	while (!input_ready())
// 	{
// 		free_all();
// 		walk(root);
// 		// if (g_count == 0)
// 		// {
// 		// 	usleep(IDLE_DELAY_US);
// 		// 	continue ;
// 		// }
// 		if (read_round_robin())
// 			break ;
// 	}
// 	free_all();
// 	free(g_src);
// 	g_src = NULL;
// 	g_cap = 0;
// 	return (0);
// }
