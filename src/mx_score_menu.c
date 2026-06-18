#include "../inc/minilibmx.h"

static bool enter_new_win(int choice, int cursor, int mapCursor);
static void print_text(WINDOW *win ,char text[][15], int cursor, t_wins wins);
static void get_input(int *cursor, int choice);

void mx_result_menu(int mapCursor,t_wins wins) {
    int yMax, xMax;
    getmaxyx(stdscr, yMax, xMax);
    char buttons[][15] = {"Main menu", "Retry", "Change map"};
    int cursor = 1;
    int choice;
    
    mvprintw(yMax/2 - 13,xMax/2 - 3, "         ");
    WINDOW *scorewin = newwin(10, 40, yMax/2 - 5, xMax/2 - 20);
    box(scorewin, 0, 0);
    refresh();
    wrefresh(scorewin);

    while(1) {
        print_text(scorewin, buttons, cursor, wins);
        choice = getch();
        get_input(&cursor, choice);

        if(enter_new_win(choice, cursor, mapCursor))
            break;
    }
}

static void print_text(WINDOW *win ,char text[][15], int cursor, t_wins wins) {
    init_pair(1, COLOR_WHITE, COLOR_BLACK);
    int space = 1;
    int winner = (wins.player_two > wins.player_one) ? 1 : 2;

    mvwprintw(win, 1, 13, "Player %d wins!", winner);
    mvwprintw(win, 3, 17, "Score");
    mvwprintw(win, 4, 17, "%d : %d", wins.player_two, wins.player_one);

    for (int i = 0; i < 3; i++) {
        if (i == cursor) {
            wattron(win, A_REVERSE);
        }
        mvwprintw(win, 7, space + 3, "%s", text[i]);
        wattroff(win, A_REVERSE);
        space += strlen(text[i]) + 4;
    }

    wrefresh(win);
}


static void get_input(int *cursor, int choice) {
    switch(choice) {
        case KEY_LEFT:
            *cursor -= 1;
            if(*cursor == -1)
                *cursor = 0;
            break;
        case KEY_RIGHT:
            *cursor += 1;
            if(*cursor == 3)
                *cursor = 2;
            break;
        default:
            break;
    }
}

static bool enter_new_win(int choice, int cursor, int mapCursor) {
    if (choice == 10) {
        if (cursor == 0) {
            clear();
            refresh();
            flushinp();
            mx_main_menu();
        }
        else if (cursor == 1) {
            t_wins wins_count = {0, 0};
            t_sizes map_size = {62, 22};

            clear();
            WINDOW *win = mx_game_field();
            mx_tank_loop(win, map_size, wins_count, mapCursor);
        }
        else if (cursor == 2) {
            clear();
            refresh();
            flushinp();
            mx_map_menu();
        }
    }
    return false;
}

