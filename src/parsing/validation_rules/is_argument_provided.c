/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   is_argument_provided.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: artem <artem@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/10 14:38:30 by artem             #+#    #+#             */
/*   Updated: 2026/06/10 14:45:13 by artem            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../cub3d.h"

int	is_argument_provided(int ac, char **av)
{
	int	err;

	err = 1;
	if (ac == 1 || !av[1] || !av[1][0])
		err = print_error("The Parameter is missing. \
			Run like this: ./cub3d maps/good/dungeon.cub");
	else if (ac > 2)
		err = print_error("There should be exactly one parameter");
	return (err);
}
