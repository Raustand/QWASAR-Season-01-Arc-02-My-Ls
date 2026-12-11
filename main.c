#include "my_ls.h"

static int	parse_flag_arg(const char *arg, t_opts *opts)
{
	size_t	i;

	i = 1;
	while (arg[i] != '\0')
	{
		if (arg[i] == 'a')
			opts->all = 1;
		else if (arg[i] == 't')
			opts->sort_time = 1;
		else
		{
			printf("my_ls: invalid option -- '%c'\n", arg[i]);
			return (1);
		}
		i++;
	}
	return (0);
}

static int	parse_args(int argc, char **argv, t_opts *opts, int *first_op)
{
	int	i;

	opts->all = 0;
	opts->sort_time = 0;
	i = 1;
	while (i < argc && argv[i][0] == '-' && argv[i][1] != '\0')
	{
		if (argv[i][1] == '-' && argv[i][2] == '\0')
		{
			i++;
			break ;
		}
		if (parse_flag_arg(argv[i], opts) != 0)
			return (1);
		i++;
	}
	*first_op = i;
	return (0);
}

static int	collect_operands(int argc, char **argv, int start,
		t_entry **files, t_entry **dirs)
{
	t_entry	*f_tail;
	t_entry	*d_tail;
	t_entry	*node;
	int		status;
	int		err;

	f_tail = NULL;
	d_tail = NULL;
	err = 0;
	while (start < argc)
	{
		node = create_entry(argv[start], argv[start], &status);
		if (!node)
		{
			printf("my_ls: cannot access '%s': No such file or directory\n",
				argv[start]);
			err = 1;
		}
		else if (node->is_dir)
			append_entry(dirs, &d_tail, node);
		else
			append_entry(files, &f_tail, node);
		start++;
	}
	return (err);
}

static int	run_operands(t_entry *files, t_entry *dirs,
		t_opts opts, int total_ops)
{
	t_entry	*curr;
	int		printed_section;
	int		err;

	err = 0;
	printed_section = 0;
	sort_entries(&files, opts);
	sort_entries(&dirs, opts);
	if (files != NULL)
	{
		print_entries(files);
		printed_section = 1;
	}
	curr = dirs;
	while (curr != NULL)
	{
		if (printed_section)
			printf("\n");
		if (process_directory(curr->name, opts, total_ops > 1) != 0)
			err = 1;
		printed_section = 1;
		curr = curr->next;
	}
	free_entries(files);
	free_entries(dirs);
	return (err);
}

int	main(int argc, char **argv)
{
	t_opts	opts;
	t_entry	*files;
	t_entry	*dirs;
	int		first_op;
	int		err;

	if (parse_args(argc, argv, &opts, &first_op) != 0)
		return (1);
	if (first_op >= argc)
		return (process_directory(".", opts, 0));
	files = NULL;
	dirs = NULL;
	err = collect_operands(argc, argv, first_op, &files, &dirs);
	if (run_operands(files, dirs, opts, argc - first_op) != 0)
		err = 1;
	return (err);
}