/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   is_map.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marvin <marvin@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/11 08:31:24 by adanilov          #+#    #+#             */
/*   Updated: 2026/05/20 10:57:37 by marvin           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../cub3d.h"

int	is_map(char *line)
{
	char	*str;

	str = skip_spaces(line);
	if (str[0] == '0' || str[0] == '1')
		return (1);
	if (ft_strchr("NSWE", str[0]))
	{
		if (str[1] && ft_isdigit(str[1]))
			return (1);
	}
	return (0);
}
