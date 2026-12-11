#include "my_ls.h"

static int	entry_comes_before(t_entry *a, t_entry *b, t_opts opts)
{
	if (opts.sort_time)
	{
		if (a->mtime.tv_sec != b->mtime.tv_sec)
			return (a->mtime.tv_sec > b->mtime.tv_sec);
		if (a->mtime.tv_nsec != b->mtime.tv_nsec)
			return (a->mtime.tv_nsec > b->mtime.tv_nsec);
	}
	return (my_strcmp(a->name, b->name) < 0);
}

static t_entry	*merge_sorted(t_entry *a, t_entry *b, t_opts opts)
{
	t_entry	dummy;
	t_entry	*tail;

	dummy.next = NULL;
	tail = &dummy;
	while (a != NULL && b != NULL)
	{
		if (entry_comes_before(a, b, opts))
		{
			tail->next = a;
			a = a->next;
		}
		else
		{
			tail->next = b;
			b = b->next;
		}
		tail = tail->next;
	}
	if (a != NULL)
		tail->next = a;
	else
		tail->next = b;
	return (dummy.next);
}

static void	split_list(t_entry *source, t_entry **front, t_entry **back)
{
	t_entry	*slow;
	t_entry	*fast;

	slow = source;
	fast = source->next;
	while (fast != NULL)
	{
		fast = fast->next;
		if (fast != NULL)
		{
			slow = slow->next;
			fast = fast->next;
		}
	}
	*front = source;
	*back = slow->next;
	slow->next = NULL;
}

void	sort_entries(t_entry **head_ref, t_opts opts)
{
	t_entry	*head;
	t_entry	*a;
	t_entry	*b;

	head = *head_ref;
	if (head == NULL || head->next == NULL)
		return ;
	split_list(head, &a, &b);
	sort_entries(&a, opts);
	sort_entries(&b, opts);
	*head_ref = merge_sorted(a, b, opts);
}