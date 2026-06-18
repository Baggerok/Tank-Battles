#include "../inc/minilibmx.h"

static bool enter_new_win(int choice, int cursor, WINDOW *win);
static void print_text(char text[][15], int cursor, int xMax, int yMax);
static void get_input(int *cursor, int choice);

void mx_pause_menu(void) {
    int yMax, xMax;
    getmaxyx(stdscr, yMax, xMax);
    char buttons[][15] = {"resume", "change map", "main menu"};
    int cursor = 0;
    int choice;

    WINDOW *pausewin = newwin(9, 20, yMax/2 - 5, xMax/2 - 10);
    box(pausewin, 0, 0);
    refresh();
    wrefresh(pausewin);

    while(1) {
        print_text(buttons, cursor, xMax, yMax);
        choice = getch();
        get_input(&cursor, choice);

        if(enter_new_win(choice, cursor, pausewin))
            break;
    }
}

static void print_text(char text[][15], int cursor, int xMax, int yMax) {
    for(int i = 0; i < 3; i++) {
        if(i == cursor) {
            wattron(stdscr,A_REVERSE);
        }
        mvprintw(yMax/2 + i - 2, xMax/2 - 5, "%s", text[i]);
        wattroff(stdscr, A_REVERSE);
    }
    refresh();
}

static void get_input(int *cursor, int choice) {
    switch(choice) {
        case KEY_UP:
            *cursor -= 1;
            if(*cursor == -1)
                *cursor = 0;
            break;
        case KEY_DOWN:
            *cursor += 1;
            if(*cursor == 3)
                *cursor = 2;
            break;
        default:
            break;
    }
}

static bool enter_new_win(int choice, int cursor, WINDOW *win) {
    if (choice == 10) {
        if (cursor == 0) {
            werase(win);
            wrefresh(win);
            delwin(win);
            return true;
        }
        else if (cursor == 1) {
            clear();
            refresh();
            flushinp();
            mx_map_menu();
            return true;
        }
        else if (cursor == 2) {
            clear();
            refresh();
            flushinp();
            mx_main_menu();
        }
    }
    return false;
}
