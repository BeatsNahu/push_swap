/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alopez-t <alopez-t@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/08 15:16:19 by alopez-t          #+#    #+#             */
/*   Updated: 2026/11/17 09:14:00 by alopez-t         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

void	*gnl_read_and_accumulate(int fd, t_gnl_list **stash, t_gnl_list **tail)
{
	char	*tmp;
	ssize_t	bytes_read;

	bytes_read = 1;
	while (!gnl_checker((*tail)) && bytes_read > 0)
	{
		tmp = (char *)malloc(sizeof(char) * ((size_t)BUFFER_SIZE + 1));
		if (!tmp)
			return (gnl_free_stash(stash));
		bytes_read = read(fd, tmp, BUFFER_SIZE);
		if (bytes_read <= 0)
			free(tmp);
		else
		{
			tmp[bytes_read] = '\0';
			if (!gnl_lstadd_back(stash, tail, tmp))
				return (gnl_free_stash(stash));
		}
	}
	if (bytes_read < 0)
		return (gnl_free_stash(stash));
	return (NULL);
}

char	*gnl_conffirm(t_gnl_list *stash)
{
	char	*line;
	size_t	i;
	size_t	k;

	line = (char *)malloc(sizeof(char) * (gnl_get_len_line(stash)) + 1);
	if (!line)
		return (NULL);
	k = 0;
	while (stash)
	{
		i = 0;
		while (stash->content[i])
		{
			line[k++] = stash->content[i];
			if (stash->content[i] == '\n')
			{
				line[k] = '\0';
				return (line);
			}
			i++;
		}
		stash = stash->next;
	}
	line[k] = '\0';
	return (line);
}

void	*gnl_recover(t_gnl_list **stash, t_gnl_list *tail)
{
	char	*new_str;
	size_t	i;
	size_t	j;

	i = gnl_get_len_line(tail);
	if (!tail->content[i])
		return (gnl_free_stash(stash));
	j = 0;
	while (tail->content[i + j])
		j++;
	new_str = (char *)malloc(sizeof(char) * j + 1);
	if (!new_str)
		return (gnl_free_stash(stash));
	j = 0;
	while (tail->content[i])
		new_str[j++] = tail->content[i++];
	new_str[j] = '\0';
	gnl_free_stash(stash);
	tail = gnl_lstnew(new_str);
	return (*stash = tail);
}

char	*get_next_line(int fd)
{
	static t_gnl_list	*stash[OPEN_MAX];
	t_gnl_list			*tail;
	char				*line;

	if (fd < 0 || fd >= OPEN_MAX || BUFFER_SIZE <= 0)
		return (NULL);
	tail = stash[fd];
	gnl_read_and_accumulate(fd, &stash[fd], &tail);
	if (!stash[fd] || !tail)
		return (NULL);
	line = gnl_conffirm(stash[fd]);
	if (!line)
		return (gnl_free_stash(&stash[fd]));
	gnl_recover(&stash[fd], tail);
	return (line);
}
