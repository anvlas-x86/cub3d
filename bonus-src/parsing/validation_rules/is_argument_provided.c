/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   is_argument_provided.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anvlasov <anvlasov@student.42warsaw.pl>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/10 14:38:30 by artem             #+#    #+#             */
/*   Updated: 2026/06/12 11:21:42 by anvlasov         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../cub3d.h"

int	is_argument_provided(int ac, char **av)
{
	int	err;

	err = 1;
	if (ac == 1 || !av[1] || !av[1][0])
	{
		err = print_error("The Parameter is missing.");
		printf("Example: ./cub3D ./maps/good/creepy.cub\n");
	}
	else if (ac > 2)
		err = print_error("There should be exactly one parameter");
	return (err);
}
