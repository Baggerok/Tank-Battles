#include "../inc/minilibmx.h"

static void print_map_names(WINDOW *inputwin, int cursor) {
    char maps_names[][10] = {"Lake", "Factory", "Hills", "Maze", "Ring", "Cross", "Hardcore", "Sniper",};

    for(int i = 0; i < MAPS_COUNT; i++) {
        if(i == cursor) {
            wattron(inputwin, A_REVERSE);
        }
        mvwprintw(inputwin, i+1 , 1, "%s", maps_names[i]);
        wattroff(inputwin, A_REVERSE);
    }
}

static void get_input(int *cursor, int choice, int *mapCursor) {
    switch(choice) {
        case ESC_KEY:
            clear();
            mx_main_menu();
            break;
        case KEY_UP:
            *cursor -= 1;
            if(*cursor == -1)
                *cursor = 0;
            *mapCursor = *cursor;
            break;
        case KEY_DOWN:
            *cursor += 1;
            if(*cursor == MAPS_COUNT)
                *cursor = MAPS_COUNT - 1;
            *mapCursor = *cursor;
            break;
        default:
            break;
    }
}

static void create_boxes(WINDOW **win, WINDOW **inputwin) {
    int yMax;
    int xMax;
    getmaxyx(stdscr, yMax, xMax);
    
    mvprintw(1, xMax / 2 - 4, "Tankmania");
    mvprintw(yMax/2 - 13, xMax / 2 - 5, "Choose Map");
    *inputwin = newwin(10, 10, yMax/2 - 11, xMax/2 - 42);
    box(*inputwin, 0, 0);
    refresh();
    wrefresh(*inputwin);
    
    *win = newwin(22, 64, yMax/2 - 11, xMax/2 - 32);
    refresh();
    box(*win, 0, 0);
    wrefresh(*win);
}

static void clear_label(void) {
    int yMax;
    int xMax;
    getmaxyx(stdscr, yMax, xMax);

    mvprintw(yMax/2 - 13, xMax / 2 - 5, "          ");
}

static void render_map(int cursor, WINDOW *win) {
    char ***map = mx_parse_map(cursor);
    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 62; j++) {
            mvwprintw(win, i + 1, j + 1, "%s", map[i][j]);
        }
    }
    wrefresh(win);
}

void mx_map_menu(void) {
    int mapCursor = 0;
    int choice = 0;
    int cursor = 0;
    WINDOW *win = NULL;
    WINDOW *inputwin = NULL;
    
    create_boxes(&win, &inputwin);
    keypad(inputwin, true);
    while(1) {
        print_map_names(inputwin, cursor);
        render_map(cursor, win);
        choice = wgetch(inputwin);
        get_input(&cursor, choice, &mapCursor);

        if(choice == 10)
            break;
    }
    werase(inputwin);
    wrefresh(inputwin);
    delwin(inputwin);
    clear_label();
    mx_start_game(win, mapCursor);
}
