#include "../inc/maps.h"
#include "../inc/minilibmx.h"

int main(void) {
    initscr();
    noecho();
    cbreak();
    curs_set(0);
    keypad(stdscr, TRUE);

    start_color();
    init_pair(2, COLOR_GREEN, COLOR_BLACK);

    t_wins wins_count = {0, 0};
    t_sizes map_size = {62, 22};

    while (true) {
        int mapCursor = 0;
        mx_main_menu();
        clear();
        WINDOW *win = mx_game_field();
        mx_tank_loop(win, map_size, wins_count, mapCursor);
    }
    endwin();
    return 0;
}
