/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   debug_log.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anvlasov <anvlasov@student.42warsaw.pl>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/22 22:20:04 by anvlasov          #+#    #+#             */
/*   Updated: 2025/06/24 11:45:45 by anvlasov         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"
#include <stdbool.h>
#include <stdarg.h>

void	debug_log(const char *format, ...)
{
	bool	debug_on;
	va_list	args;

#ifndef DEBUG
# define DEBUG 0
#endif

	debug_on = DEBUG;
	if (debug_on)
	{
		printf(">>>\t");
		va_start(args, format);
		vprintf(format, args);
		va_end(args);
		printf("\t<<<");
	}
}
