/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   trig.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: baal <baal@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/13 15:12:30 by lstarek           #+#    #+#             */
/*   Updated: 2026/12/14 19:14:56 by baal             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "complex_math.h"

// Taylor series (=polynomial approximation) of the cos() function.
float	cos_taylor(float x)
{
	return (1
		- ((x * x) / 2.0)
		+ ((x * x * x * x) / 24.0)
		- (x * x * x * x * x * x) / 720.0);
}

// Wraps the number around a small range and abuses the symmetry of the sine function.
// The final calculation is done using a taylor approximation.
float	ft_cos(float x)
{
	if (x < 0)
		x = -x;
	while (x > TWOPI)
		x -= TWOPI;
	if (is_eq_float(0.0, x))
		return (1);
	if (x < HALFPI)
		return cos_taylor(x);
	if (x >= HALFPI && x < PI)
		return (-cos_taylor(HALFPI - (x - HALFPI)));
	if (x >= PI && x < PIANDHALF)
		return (-cos_taylor(x - PI));
	else
	 	return (cos_taylor(HALFPI - (x - PIANDHALF)));
}

// Calculates sin(x) based on cos(x)
float	ft_sin(float x)
{
	return (ft_cos(x - HALFPI));
}
