/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   is_file_valid.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: artem <artem@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/10 12:00:34 by artem             #+#    #+#             */
/*   Updated: 2026/06/10 12:03:01 by artem            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../cub3d.h"

int	is_file_valid(char *path)
{
	if (ft_strncmp(get_file_extension(path), "cub", 3) != 0)
	{
		print_error("The file extension is not valid");
		return (0);
	}
	return (1);
}
