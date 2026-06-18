#ifndef MINILIBMX_H
#define MINILIBMX_H

#include <ncurses.h>
#include <stdlib.h>
#include "tank.h"
#include "player.h"
#include "maps.h"

void mx_main_menu(void);
void mx_map_menu(void);
void mx_start_game(WINDOW *win, int mapCursor);
WINDOW *mx_game_field(void);
void mx_pause_menu(void);
void mx_win_menu(t_wins wins);
void mx_result_menu(int mapCursor,t_wins wins);

#endif
