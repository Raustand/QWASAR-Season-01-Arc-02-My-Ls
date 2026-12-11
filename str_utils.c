#include "my_ls.h"

size_t	my_strlen(const char *s)
{
	size_t	len;

	len = 0;
	if (!s)
		return (0);
	while (s[len] != '\0')
		len++;
	return (len);
}

int	my_strcmp(const char *s1, const char *s2)
{
	size_t	i;

	i = 0;
	while (s1[i] != '\0' && s2[i] != '\0' && s1[i] == s2[i])
		i++;
	return ((unsigned char)s1[i] - (unsigned char)s2[i]);
}

char	*my_strdup(const char *s)
{
	size_t	len;
	size_t	i;
	char	*dup;

	if (!s)
		return (NULL);
	len = my_strlen(s);
	dup = (char *)malloc(sizeof(char) * (len + 1));
	if (!dup)
		return (NULL);
	i = 0;
	while (i < len)
	{
		dup[i] = s[i];
		i++;
	}
	dup[i] = '\0';
	return (dup);
}

char	*my_path_join(const char *dir, const char *file)
{
	size_t	dlen;
	size_t	flen;
	size_t	i;
	size_t	j;
	char	*joined;

	dlen = my_strlen(dir);
	flen = my_strlen(file);
	joined = (char *)malloc(sizeof(char) * (dlen + flen + 2));
	if (!joined)
		return (NULL);
	i = 0;
	while (i < dlen)
	{
		joined[i] = dir[i];
		i++;
	}
	if (dlen > 0 && dir[dlen - 1] != '/')
		joined[i++] = '/';
	j = 0;
	while (j < flen)
		joined[i++] = file[j++];
	joined[i] = '\0';
	return (joined);
}