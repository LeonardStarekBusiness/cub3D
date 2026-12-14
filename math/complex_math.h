/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex_math.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: baal <baal@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/13 14:24:55 by lstarek           #+#    #+#             */
/*   Updated: 2026/12/14 19:21:22 by baal             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef COMPLEX_MATH_H
# define COMPLEX_MATH_H
# include <stdbool.h>
# include <stdio.h>
# define PI 3.14159265358979323846
# define THREEQUARTERPI 2.35619449
# define HALFPI 1.57079632679
# define TWOPI 6.28318530718
# define PIANDHALF 4.71238898038
# define THREEHALFS 1.5F
# define DEGTORAD 0.01745329251
# define FASTMATH 1

// The vector can be interpreted as a vector or complex number
// depending on the operation.
// This is why a union is used.
// invoke u_vec2.vector for vector math operations
// and u_vec2.complex for complex math operations.
typedef struct s_complex
{
	float		real;
	float		i;
}				t_complex;

typedef struct s_vector
{
	float		x;
	float		y;
}				t_vector;

typedef union u_vec2
{
	t_complex	complex;
	t_vector	vector;
}				t_vec2;

// COMPLEX NUMBER BASIC OPERATIONS
t_complex	c_square(t_complex num);
t_complex	c_multiply(t_complex num1, t_complex num2);
t_complex	c_power(t_complex num, int exp);
t_complex	c_abs(t_complex num);
t_complex	c_add(t_complex num1, t_complex num2);

// VECTOR MATH
t_vector	vec_add(t_vector num1, t_vector num2);
t_vector	vec_abs(t_vector complex);
t_vector	vec_sub(t_vector v1, t_vector v2);
float		vec_dot(t_vector a, t_vector b);
float		vec_magnitude(t_vector vec);
t_vector	vec_normalize(t_vector vec);

// TRIG AND ROTATIONS
float		ft_sin(float x);
float		ft_cos(float x);
t_complex	c_rotate(t_complex vec, float deg);
float		ft_atan2(float y, float x);

// HELPERS
void		print_complex(t_complex num);
bool		is_eq_float(float num1, float num2);
bool		is_eq_complex(t_complex num1, t_complex num2);

// Square root
float		fast_sqrt(float x);

// ROUNDING
float		ft_min(float a, float b);
float		ft_max(float a, float b);
float		ft_clamp(float num, float min, float max);
float		ft_floor(float num);
float		ft_ceil(float num);
int			abs_int(int num);
float		abs_float(float num);
int			ftoi(float num);

#endif //COMPLEX_MATH_H
