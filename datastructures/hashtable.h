/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hashtable.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: baal <baal@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/30 13:58:30 by lstarek           #+#    #+#             */
/*   Updated: 2026/12/14 08:58:46 by baal             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef HASHTABLE_H
# define HASHTABLE_H
# include <stdbool.h>
# include <stdlib.h>
# include "../arena/arena.h"

typedef struct s_list_node
{
	unsigned long	key;
	void			*value;
	struct s_list_node	*next;
}				t_list_node;

typedef struct s_hashtable
{
	unsigned long	size;
	t_list_node			**lists;
}				t_hashtable;

t_hashtable	*new_hashtable(unsigned long m);
void		delete_hashtable(t_hashtable *table);
bool		hash_insert(t_hashtable *table, unsigned long key, void *value);
void		*hash_get(t_hashtable *table, unsigned long key);
t_list_node		*ft_listnew(unsigned long key, void *value);
bool		ft_listadd(t_list_node *list, unsigned long key, void *value);
void		ft_listfree(t_list_node *ptr);

#endif //HASHTABLE_H