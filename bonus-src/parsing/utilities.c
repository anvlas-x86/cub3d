/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utilities.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adanilov <adanilov@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/30 12:37:15 by username          #+#    #+#             */
/*   Updated: 2026/06/09 19:02:52 by adanilov         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

char	*skip_spaces(char *str)
{
	while (*str == ' ')
		str++;
	return (str);
}

void	trim_trailing_spaces(char *line)
{
	int	len;
	int	has_newline;

	if (!line || *line == '\0')
		return ;
	len = ft_strlen(line) - 1;
	has_newline = 0;
	if (line[len] == '\n')
	{
		has_newline = 1;
		line[len] = '\0';
		len--;
	}
	while (len >= 0 && line[len] == ' ')
	{
		line[len] = '\0';
		len--;
	}
	if (has_newline)
		line[len + 1] = '\n';
}

int	is_rgb(char *str)
{
	int	val;
	int	i;
	int	digits;

	if (!str)
		return (0);
	i = 0;
	while (i++ < 3)
	{
		val = 0;
		digits = 0;
		while (ft_isdigit(*str))
		{
			val = val * 10 + (*str++ - '0');
			digits++;
		}
		if (digits == 0 || val > 255)
			return (0);
		if (i < 3 && *str != ',')
			return (0);
		if (i < 3)
			str++;
	}
	return (*str == '\0' || *str == '\n');
}

int	print_error(char *msg)
{
	printf("%sERROR: %s%s\n", COLOR_RED, msg, COLOR_RESET);
	return (0);
}

char	*get_file_extension(char *path)
{
	size_t	len;
	size_t	i;

	if (!path || !ft_strchr(path, '.'))
		return ("");
	len = ft_strlen(path);
	i = 0;
	while (path[len - 1 - i] != '.')
		i++;
	path += len - i;
	return (path);
}
