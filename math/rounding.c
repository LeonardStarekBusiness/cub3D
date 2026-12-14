/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rounding.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: baal <baal@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/13 19:26:06 by lstarek           #+#    #+#             */
/*   Updated: 2026/12/14 14:51:05 by baal             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "limits.h"

float	ft_min(float a, float b)
{
	if (a < b)
		return (a);
	return (b);
}

float	ft_max(float a, float b)
{
	if (a > b)
		return (a);
	return (b);
}

float	ft_clamp(float num, float min, float max)
{
	if (num < min)
		return (min);
	if (num > max)
		return (max);
	return (num);
}

float	ft_floor(float num)
{
	long long	n;
	float		d;

	if (num >= (float)LLONG_MAX || num <= (float)LLONG_MIN || num != num)
	{
		return (num);
	}
	n = (long long)num;
	d = (float)n;
	if (d == num || num >= 0)
		return (d);
	else
		return (d - 1);
}

float	ft_ceil(float num)
{
	long long	n;
	float		d;

	if (num >= (float)LLONG_MAX || num <= (float)LLONG_MIN || num != num)
	{
		return (num);
	}
	n = (long long)num;
	d = (float)n;
	if (d == num || num >= 0)
		return (d + 1);
	else
		return (d);
}

//min max clamp floor ceil
