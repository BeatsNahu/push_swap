/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alopez-t <alopez-t@student.42barcelona.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/08 15:16:28 by alopez-t          #+#    #+#             */
/*   Updated: 2026/11/17 09:14:00 by alopez-t         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 1024
# endif

# ifndef OPEN_MAX
#  define OPEN_MAX 1024
# endif

# include <stddef.h>
# include <stdlib.h>
# include <unistd.h>

typedef struct s_gnl_list
{
	char				*content;
	struct s_gnl_list	*next;
}						t_gnl_list;

char					*get_next_line(int fd);
void					*gnl_recover(t_gnl_list **stash, t_gnl_list *tail);
char					*gnl_conffirm(t_gnl_list *stash);
void					*gnl_read_and_accumulate(int fd, t_gnl_list **stash,
							t_gnl_list **tail);

int						gnl_checker(t_gnl_list *node);
size_t					gnl_get_len_line(t_gnl_list *lst);
t_gnl_list				*gnl_lstnew(void *content);
int						gnl_lstadd_back(t_gnl_list **lst, t_gnl_list **tail,
							void *content);
void					*gnl_free_stash(t_gnl_list **list);

#endif
