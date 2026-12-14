/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex_compare.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: baal <baal@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/13 14:44:05 by lstarek           #+#    #+#             */
/*   Updated: 2026/12/14 14:50:55 by baal             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "complex_math.h"

void	print_complex(t_complex num)
{
	printf("<%f, %f>\n", num.real, num.i);
}

bool	is_eq_float(float num1, float num2)
{
	if (num1 == num2)
		return (1);
	if ((num1 - num2) > 0.001)
		return (0);
	if ((num2 - num1) > 0.001)
		return (0);
	return (1);
}

bool	is_eq_complex(t_complex num1, t_complex num2)
{
	return (is_eq_float(num1.real, num2.real)
		&& is_eq_float(num1.real, num2.real));
}
