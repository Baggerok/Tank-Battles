#include "../inc/minilibmx.h"

static bool enter_new_win(int choice, int cursor);
static void print_text(char text[][15], int cursor, int xMax, int yMax);
static void get_input(int *cursor, int choice);

void mx_main_menu(void) {
    int yMax, xMax;
    getmaxyx(stdscr, yMax, xMax);
    char buttons[][15] = {"start", "how to play", "statistics","exit"};
    int cursor = 0;
    int choice;
    refresh();
    mvprintw(1, xMax / 2 - 4, "Tankmania");
    while(1) {
        print_text(buttons, cursor, xMax, yMax);
        choice = getch();
        get_input(&cursor, choice);

        if(enter_new_win(choice, cursor))
            break;
    }
}

static void print_text(char text[][15], int cursor, int xMax, int yMax)
{
    init_pair(1, COLOR_WHITE, COLOR_BLACK);

    for(int i = 0; i < 4; i++) {
        if(i == cursor) {
            wattron(stdscr,A_REVERSE);
        }
        mvprintw(yMax/2 - 2 + i, xMax/2 - 5, "%s", text[i]);
        wattroff(stdscr, A_REVERSE);
    }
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
            if(*cursor == 4)
                *cursor = 3;
            break;
        default:
            break;
    }
}

static bool enter_new_win(int choice, int cursor) {
    int yMax;
    int xMax;
    getmaxyx(stdscr, yMax, xMax);
    
    if (choice == 10) {
        if (cursor == 0) {
            clear();
            flushinp();
            mx_map_menu();
            return true;
        }
        else if (cursor == 1) {
            char** instruction = mx_parse_instruction();
            clear();
            for (int i = 0; i < 45; i++) {
                mvprintw(0 + i, 14, "%s", instruction[i]); 
            }
            
            refresh();

            int chg = 0;
            while (chg != 10 && chg != ' ') {
                chg = getch();
            }
            clear();
        }
        else if (cursor == 2) {
            clear();
            mvprintw(yMax / 2, xMax / 2 - 10, "Work in progress...");
            int chg = 0;
            while ((chg != 10)) {
                chg = getch();
            }
            clear();
        }
        else if (cursor == 3) {
            endwin();
            exit(0);
        }
    }
    return false;
}
