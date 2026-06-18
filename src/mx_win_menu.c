#include "../inc/minilibmx.h"

static void print_text(WINDOW *round_win, t_wins wins);

void mx_win_menu(t_wins wins) {
    int yMax, xMax;

    getmaxyx(stdscr, yMax, xMax);
    WINDOW *round_win = newwin(8, 30, yMax / 2 - 4, xMax / 2 - 15);
    box(round_win, 0, 0);
    wrefresh(round_win);

    print_text(round_win, wins);
    wrefresh(round_win);
    int ch = 0;
    while ((ch != 10 && ch != ' ')) {
        ch = getch();
    }
    werase(round_win);
    wrefresh(round_win);
    delwin(round_win);
}

static void print_text(WINDOW *round_win, t_wins wins) {
    int winner = (wins.player_two > wins.player_one) ? 1 : 2;

    mvwprintw(round_win, 2, 11, "Round %d", wins.player_one + wins.player_two);
    mvwprintw(round_win, 3, 8, "Player %d wins!", winner);
    mvwprintw(round_win, 5, 12, "%d : %d", wins.player_two, wins.player_one);
    wrefresh(round_win);
}
