/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex_math.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lstarek <lstarek@student.42vienna.com      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/13 14:24:55 by lstarek           #+#    #+#             */
/*   Updated: 2026/09/13 14:24:57 by lstarek          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "complex_math.h"

// Represents the length of a vector.
double	vec_magnitude(t_vector vec)
{
	return (fast_sqrt(vec.x * vec.x + vec.y * vec.y));
}

// Creates a vector of same orientation but magnitude 1
t_vector	vec_normalize(t_vector vec)
{
	double	m;

	m = vec_magnitude(vec);
	return ((t_vector){vec.x / m, vec.y / m});
}
