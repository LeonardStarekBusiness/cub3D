/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hashtable.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: baal <baal@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/30 14:04:32 by lstarek           #+#    #+#             */
/*   Updated: 2026/12/14 09:03:31 by baal             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "hashtable.h"

t_hashtable	*new_hashtable(unsigned long m)
{
	t_hashtable		*new;
	unsigned long	i;

	i = 0;
	new = arena_malloc(sizeof(t_hashtable));
	if (!new)
		return (NULL);
	new->lists = arena_malloc(m * sizeof(t_list_node));
	while (i < m)
	{
		new->lists[i] = NULL;
		i++;
	}
	if (!new->lists)
		return (NULL);
	new->size = m;
	return (new);
}

void	delete_hashtable(t_hashtable *table)
{
	unsigned long	i;

	if (!table)
		return ;
	i = 0;
	while (i < table->size)
	{
		ft_listfree(table->lists[i]);
		i++;
	}
	arena_free(table->lists);
	table->lists = NULL;
	arena_free(table);
}

unsigned long	hash(unsigned long key, unsigned long m)
{
	return (key % m);
}

bool	hash_insert(t_hashtable *table, unsigned long key, void *value)
{
	int	i;

	i = hash(key, table->size);
	if (table->lists[i])
		return (ft_listadd(table->lists[i], key, value));
	else
		table->lists[i] = ft_listnew(key, value);
	return (0);
}

void	*hash_get(t_hashtable *table, unsigned long key)
{
	int		i;
	t_list_node	*lst;

	i = hash(key, table->size);
	lst = table->lists[i];
	while (lst)
	{
		if (lst->key == key)
			return (lst->value);
		lst = lst->next;
	}
	return (NULL);
}
