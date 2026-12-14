# include <math.h>
# include "complex_math.h"

float	ft_arctan(float x)
{
	return (x
		 - (x * x * x) / 3
		 + (x * x * x * x) / 5
		 - (x * x * x * x * x * x * x) / 7);
}

float	ft_atan2(float y, float x)
{
	if (x > 0)
		return (ft_arctan(y / x));
	if (x < 0 && y >= 0)
		return (ft_arctan(y / x) + PI);
	if (x < 0 && y < 0)
		return (ft_arctan(y / x) - PI);
	if (!x && y > 0)
		return (HALFPI);
	if (!x && y < 0)
		return (-HALFPI);
	return (0.0 / 0.0);
}