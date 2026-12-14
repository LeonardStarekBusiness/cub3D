/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   linkedlist.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: baal <baal@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/30 14:11:28 by lstarek           #+#    #+#             */
/*   Updated: 2026/12/14 09:07:13 by baal             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "hashtable.h"

t_list_node	*ft_listnew(unsigned long key, void *value)
{
	t_list_node	*new;

	new = arena_malloc(sizeof(t_list_node));
	new->key = key;
	new->value = value;
	new->next = NULL;
	return (new);
}

bool	ft_listadd(t_list_node *list, unsigned long key, void *value)
{
	t_list_node			*appendix;

	if (!list)
		return (1);
	while (list)
	{
		if (list->key == key)
		{
			arena_free(list->value);
			list->value = value;
			return (0);
		}
		if (!list->next)
			break ;
		list = list->next;
	}
	appendix = arena_malloc(sizeof(t_list_node));
	if (!appendix)
		return (1);
	appendix->key = key;
	appendix->value = value;
	appendix->next = NULL;
	list->next = appendix;
	return (0);
}

void	ft_listfree(t_list_node *ptr)
{
	if (!ptr)
		return ;
	if (ptr->next == NULL)
	{
		arena_free(ptr->value);
		arena_free(ptr);
	}
	else
	{
		ft_listfree(ptr->next);
		arena_free(ptr->value);
		arena_free(ptr);
	}
}
