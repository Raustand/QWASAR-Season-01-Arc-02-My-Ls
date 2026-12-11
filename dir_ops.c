#include "my_ls.h"

t_entry	*create_entry(const char *name, const char *full_path, int *status)
{
	struct stat	st;
	t_entry		*node;

	if (lstat(full_path, &st) < 0)
	{
		*status = -1;
		return (NULL);
	}
	node = (t_entry *)malloc(sizeof(t_entry));
	if (!node)
	{
		*status = -2;
		return (NULL);
	}
	node->name = my_strdup(name);
	node->full_path = my_strdup(full_path);
	if (!node->name || !node->full_path)
	{
		free(node->name);
		free(node->full_path);
		free(node);
		*status = -2;
		return (NULL);
	}
	node->mtime = st.st_mtim;
	node->is_dir = S_ISDIR(st.st_mode);
	node->next = NULL;
	*status = 0;
	return (node);
}

void	append_entry(t_entry **head, t_entry **tail, t_entry *node)
{
	if (!node)
		return ;
	if (*head == NULL)
	{
		*head = node;
		*tail = node;
	}
	else
	{
		(*tail)->next = node;
		*tail = node;
	}
}

void	free_entries(t_entry *head)
{
	t_entry	*tmp;

	while (head != NULL)
	{
		tmp = head->next;
		free(head->name);
		free(head->full_path);
		free(head);
		head = tmp;
	}
}

void	print_entries(t_entry *head)
{
	while (head != NULL)
	{
		printf("%s\n", head->name);
		head = head->next;
	}
}

static t_entry	*read_dir_entries(DIR *dir, const char *path, t_opts opts)
{
	struct dirent	*dp;
	t_entry			*head;
	t_entry			*tail;
	t_entry			*node;
	char			*joined;
	int				status;

	head = NULL;
	tail = NULL;
	dp = readdir(dir);
	while (dp != NULL)
	{
		if (opts.all || dp->d_name[0] != '.')
		{
			joined = my_path_join(path, dp->d_name);
			if (joined)
			{
				node = create_entry(dp->d_name, joined, &status);
				free(joined);
				if (node)
					append_entry(&head, &tail, node);
			}
		}
		dp = readdir(dir);
	}
	return (head);
}

int	process_directory(const char *path, t_opts opts, int show_header)
{
	DIR		*dir;
	t_entry	*entries;

	if (show_header)
		printf("%s:\n", path);
	dir = opendir(path);
	if (!dir)
	{
		printf("my_ls: cannot open directory '%s': Permission denied\n", path);
		return (1);
	}
	entries = read_dir_entries(dir, path, opts);
	closedir(dir);
	sort_entries(&entries, opts);
	print_entries(entries);
	free_entries(entries);
	return (0);
}