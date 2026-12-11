#ifndef MY_LS_H
# define MY_LS_H

# include <dirent.h>
# include <stdlib.h>
# include <stdio.h>
# include <sys/stat.h>
# include <sys/types.h>
# include <time.h>
# include <unistd.h>

typedef struct s_opts
{
	int	all;
	int	sort_time;
}	t_opts;

typedef struct s_entry
{
	char			*name;
	char			*full_path;
	struct timespec	mtime;
	int				is_dir;
	struct s_entry	*next;
}	t_entry;

/* str_utils.c */
size_t	my_strlen(const char *s);
int		my_strcmp(const char *s1, const char *s2);
char	*my_strdup(const char *s);
char	*my_path_join(const char *dir, const char *file);

/* sort.c */
void	sort_entries(t_entry **head_ref, t_opts opts);

/* dir_ops.c */
t_entry	*create_entry(const char *name, const char *full_path, int *status);
void	append_entry(t_entry **head, t_entry **tail, t_entry *node);
void	free_entries(t_entry *head);
void	print_entries(t_entry *head);
int		process_directory(const char *path, t_opts opts, int show_header);

#endif