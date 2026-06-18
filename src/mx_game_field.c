#include "../inc/minilibmx.h"

WINDOW *mx_game_field(void) {
    int yMax, xMax;
    getmaxyx(stdscr, yMax, xMax);
    WINDOW *win = newwin(22, 64, yMax/2 - 11, xMax/2 - 32);
    
    refresh();
    box(win, 0, 0);
    wrefresh(win);


    return win;
}
