#include "../../cub3d.h"

/* Helper: check if coordinates are inside a wall or out of map bounds */
static int is_wall(t_data *d, float x, float y)
{
    int mx = (int)x >> 6;
    int my = (int)y >> 6;

    if (mx < 0 || my < 0 || my >= d->map_h || !d->map[my])
        return (1);
    if (mx >= (int)ft_strlen(d->map[my]))
        return (1);
    return (d->map[my][mx] == '1' || d->map[my][mx] == ' ');
}

/* Helper: ensure a square around the player is free of walls */
static int is_safe(t_data *d, float x, float y)
{
    const int os = 20;
    return (!is_wall(d, x - os, y - os) &&
            !is_wall(d, x + os, y - os) &&
            !is_wall(d, x - os, y + os) &&
            !is_wall(d, x + os, y + os));
}

/* Update player position and orientation based on current key flags */
void update_player(t_data *d)
{
    float nx = 0;
    float ny = 0;

    /* rotation */
    if (d->left)
        d->pa = fix_ang((int)(d->pa + 1.5));
    if (d->right)
        d->pa = fix_ang((int)(d->pa - 1.5));
    d->pdx = cos(deg_to_rad((int)d->pa));
    d->pdy = -sin(deg_to_rad((int)d->pa));

    /* forward / backward */
    if (d->w || d->up)
    {
        nx += d->pdx * 1.5;
        ny += d->pdy * 1.5;
    }
    if (d->s || d->down)
    {
        nx -= d->pdx * 1.5;
        ny -= d->pdy * 1.5;
    }
    /* strafing */
    if (d->a)
    {
        nx += d->pdy * 1.5;
        ny -= d->pdx * 1.5;
    }
    if (d->d)
    {
        nx -= d->pdy * 1.5;
        ny += d->pdx * 1.5;
    }
    /* apply movement only if the destination is safe */
    if (is_safe(d, d->px + nx, d->py))
        d->px += nx;
    if (is_safe(d, d->px, d->py + ny))
        d->py += ny;
}
