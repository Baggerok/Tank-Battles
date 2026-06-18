#include "../inc/minilibmx.h"

void mx_start_game(WINDOW *win, int mapCursor)
{
    t_wins wins_count = {0, 0};
    t_sizes map_size = {62, 22};

    mx_tank_loop(win, map_size, wins_count, mapCursor);
}
