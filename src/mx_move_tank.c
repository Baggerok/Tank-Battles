#include "../inc/tank.h"

static void nanosleeps_for(double seconds) {
    struct timespec req = {0};
    req.tv_sec = (time_t)seconds;
    req.tv_nsec = (long)((seconds - req.tv_sec) * 1E9);
    nanosleep(&req, NULL);
}

static void draw_tank(WINDOW *win, int y, int x, Direction dir, bool no_action, int color) { 
    init_pair(1, COLOR_BLUE, COLOR_BLACK);
    init_pair(2, COLOR_RED, COLOR_BLACK);
    wattron(win, COLOR_PAIR(color));

    if (no_action) {
        mvwprintw(win, y, x, "|0|");
    } else {
        switch (dir) {
            case UP:    mvwprintw(win, y, x, "/0\\"); break; 
            case RIGHT: mvwprintw(win, y, x, "|0>"); break;
            case DOWN:  mvwprintw(win, y, x, "\\0/"); break;
            case LEFT:  mvwprintw(win, y, x, "<0|"); break;
            case NO_ACT: mvwprintw(win, y, x, "|0|"); break;
        }
    }

    wattroff(win, COLOR_PAIR(color));
}

static void clear_tank(WINDOW *win, int y, int x) {
    mvwprintw(win, y, x, "   ");
}

static void mapDrawing(WINDOW *win, char*** map) {
    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 62; j++) {
            mvwprintw(win, i + 1, j + 1, "%s", map[i][j]);
        }
    }
}

static void get_spawn_point(int mapCursor, int *spawn_x1, int *spawn_y1, int *spawn_x2, int *spawn_y2) {
    int spawn_points[8][2][2] = {
        {{4, 10}, {57, 10}},
        {{5, 11}, {56, 10}},
        {{5, 18}, {55, 5}},
        {{9, 16}, {52, 5}},
        {{4, 5}, {57, 17}},
        {{10, 16}, {53, 16}},
        {{9, 19}, {53, 4}},
        {{4, 8}, {56, 13}}
    };

    srand(time(NULL));
    int first_index = rand() % 2;
    int second_index = 1 - first_index;

    *spawn_x1 = spawn_points[mapCursor % 8][first_index][0];
    *spawn_y1 = spawn_points[mapCursor % 8][first_index][1];

    *spawn_x2 = spawn_points[mapCursor % 8][second_index][0];
    *spawn_y2 = spawn_points[mapCursor % 8][second_index][1];
}

static bool can_move(int new_y, int new_x, Tank *other_player) {
    if (new_y == other_player->y) {
        if (new_x == other_player->x || new_x == other_player->x + 1 || new_x == other_player->x - 1) {
            return false;
        }
    }

    return true;
}

static void render_round(t_wins wins_count) {
    int yMax;
    int xMax;
    getmaxyx(stdscr, yMax, xMax);
    mvprintw(yMax/2 - 13,xMax/2 - 3, "Round %d", wins_count.player_one + wins_count.player_two + 1);
}

static bool check_bullet_hits_player1(Bullet *bullets, int i, Tank *player1, int next_x, int next_y) {
    return (bullets[i].shooter == 2 && 
            ((next_x == player1->x) || (next_x == player1->x + 1) || (next_x == player1->x + 2)) &&
            next_y == player1->y);
}

static bool check_bullet_hits_player2(Bullet *bullets, int i, Tank *player2, int next_x, int next_y) {
    return (bullets[i].shooter == 1 && 
            ((next_x == player2->x) || (next_x == player2->x + 1) || (next_x == player2->x + 2)) &&
            next_y == player2->y);
}

static bool check_bullet_hits_obstacle(char ***map, t_sizes map_size, int next_x, int next_y) {
    return (next_y - 1 < 0 || next_y + 1 >= map_size.height || 
            next_x - 1 < 0 || next_x - 1 >= map_size.width ||
            map[next_y - 1][next_x - 1][0] != ' ');
}


static void process_bullets(WINDOW *win, Bullet bullets[], Tank *player1, Tank *player2, t_sizes map_size, char ***map, t_wins *wins_count, int mapCursor) {
    for (int i = 0; i < 10; i++) {
        if (bullets[i].active) {
            int dx = 0, dy = 0;
            switch (bullets[i].direction) {
                case UP:    dy = -1; break;
                case DOWN:  dy = 1; break;
                case LEFT:  dx = -1; break;
                case RIGHT: dx = 1; break;
                default: continue;
            }

            int next_x = bullets[i].x + dx;
            int next_y = bullets[i].y + dy;

            // 🛑 **Check if bullet hits Player 1 (but was shot by Player 2)**
            if (check_bullet_hits_player1(bullets, i, player1, next_x, next_y)) {
                wins_count->player_two++;
                bullets[i].active = false;
                mx_win_menu(*wins_count);

                if (wins_count->player_two >= MAX_ROUNDS) {
                    werase(win); 
                    wrefresh(win);
                    mx_result_menu(mapCursor, *wins_count);
                    return;
                }

                mx_tank_loop(win, map_size, *wins_count, mapCursor);
                return;
            }

            // 🛑 **Check if bullet hits Player 2 (but was shot by Player 1)**
            if (check_bullet_hits_player2(bullets, i, player2, next_x, next_y)) {

                wins_count->player_one++;
                bullets[i].active = false;
                mx_win_menu(*wins_count);

                if (wins_count->player_one >= MAX_ROUNDS) {
                    werase(win);
                    wrefresh(win);
                    mx_result_menu(mapCursor, *wins_count);
                    return;
                }

                mx_tank_loop(win, map_size, *wins_count, mapCursor);
                return;
            }

            // 🛑 **Check if bullet hits a wall or obstacle**
            if (check_bullet_hits_obstacle(map, map_size, next_x, next_y)) {
                bullets[i].active = false; // Stop bullet
                continue;
            }

            // ✅ **Move the bullet only if no collisions happened**
            bullets[i].x = next_x;
            bullets[i].y = next_y;
            mvwprintw(win, bullets[i].y, bullets[i].x, "@");
        }
    }
}




void mx_tank_loop(WINDOW *win, t_sizes map_size, t_wins wins_count, int mapCursor) {
    int spawn_x1, spawn_y1, spawn_x2, spawn_y2;

    get_spawn_point(mapCursor, &spawn_x1, &spawn_y1, &spawn_x2, &spawn_y2);
    Tank tanks[2] = {
        {spawn_x1, spawn_y1, NO_ACT, false, 1},
        {spawn_x2, spawn_y2, NO_ACT, false, 2}
    };

    Tank *player1 = &tanks[0];
    Tank *player2 = &tanks[1];

    time_t last_action_player1 = time(NULL);
    time_t last_action_player2 = time(NULL);

    Bullet bullets[10];

    for (int i = 0; i < 10; i++) bullets[i].active = false;

    char*** map = mx_parse_map(mapCursor);
    if (!map) {
        wprintw(win, "Error loading map\n");
        return;
    }

    // Draw initial map
    render_round(wins_count);
    mapDrawing(win, map);
    draw_tank(win, player1->y, player1->x, player1->direction, player1->no_action, player1->color);
    draw_tank(win, player2->y, player2->x, player2->direction, player2->no_action, player2->color);
    wrefresh(win);
    nodelay(stdscr, TRUE);

    int ch;
    while (1) {
        time_t current_time = time(NULL);

        player1->no_action = (current_time - last_action_player1 >= NO_ACTION_TIME);
        player2->no_action = (current_time - last_action_player2 >= NO_ACTION_TIME);

        clear_tank(win, player1->y, player1->x);
        clear_tank(win, player2->y, player2->x);

        for (int i = 0; i < 10; i++) {
            if (bullets[i].active) {
                mvwprintw(win, bullets[i].y, bullets[i].x, " "); // Clear old bullet position
            }
        }

        ch = getch();
        if (ch == 'q') break;

        int new_y = player1->y, new_x = player1->x;
        int new_y_2 = player2->y, new_x_2 = player2->x;
        
        bool moved_p1 = false;
        bool moved_p2 = false;

        switch (ch)
        {
        case ESC_KEY:
            mx_pause_menu();
            map = mx_parse_map(mapCursor);
            mapDrawing(win, map);
            wrefresh(win);
            break;

        case 'w':
        case 'W':
            if (new_y_2 > 1 &&
                map[new_y_2 - 2][new_x_2][0] == ' ' &&
                map[new_y_2 - 2][new_x_2 + 1][0] == ' ' &&
                map[new_y_2 - 2][new_x_2 - 1][0] == ' ' &&
                can_move(new_y_2 - 1, new_x_2, player1) &&
                can_move(new_y_2 - 1, new_x_2 + 1, player1) &&
                can_move(new_y_2 - 1, new_x_2 - 1, player1))
            {
                new_y_2--;
                player2->direction = UP;
                moved_p2 = true;
            }
            break;

        case 's':
        case 'S':
            if (new_y_2 + 1 < map_size.height - 1 &&
                map[new_y_2][new_x_2][0] == ' ' &&
                map[new_y_2][new_x_2 + 1][0] == ' ' &&
                map[new_y_2][new_x_2 - 1][0] == ' ' &&
                can_move(new_y_2 + 1, new_x_2, player1) &&
                can_move(new_y_2 + 1, new_x_2 + 1, player1) &&
                can_move(new_y_2 + 1, new_x_2 - 1, player1))
            {
                new_y_2++;
                player2->direction = DOWN;
                moved_p2 = true;
            }
            break;

        case 'a':
        case 'A':
            if (new_x_2 > 1 &&
                map[new_y_2 - 1][new_x_2 - 2][0] == ' ' &&
                can_move(new_y_2, new_x_2 - 2, player1))
            {
                new_x_2--;
                player2->direction = LEFT;
                moved_p2 = true;
            }
            break;

        case 'd':
        case 'D':
            if (new_x_2 + 1 < map_size.width - 1 &&
                map[new_y_2 - 1][new_x_2 + 2][0] == ' ' &&
                can_move(new_y_2, new_x_2 + 2, player1))
            {
                new_x_2++;
                player2->direction = RIGHT;
                moved_p2 = true;
            }
            break;

        case KEY_UP:
            if (new_y > 1 &&
                map[new_y - 2][new_x][0] == ' ' &&
                map[new_y - 2][new_x + 1][0] == ' ' &&
                map[new_y - 2][new_x - 1][0] == ' ' &&
                can_move(new_y - 1, new_x, player2) &&
                can_move(new_y - 1, new_x + 1, player2) &&
                can_move(new_y - 1, new_x - 1, player2))
            {
                new_y--;
                player1->direction = UP;
                moved_p1 = true;
            }
            break;

        case KEY_DOWN:
            if (new_y + 1 < map_size.height - 1 &&
                map[new_y][new_x][0] == ' ' &&
                map[new_y][new_x + 1][0] == ' ' &&
                map[new_y][new_x - 1][0] == ' ' &&
                can_move(new_y + 1, new_x, player2) &&
                can_move(new_y + 1, new_x + 1, player2) &&
                can_move(new_y + 1, new_x - 1, player2))
            {
                new_y++;
                player1->direction = DOWN;
                moved_p1 = true;
            }
            break;

        case KEY_LEFT:
            if (new_x > 1 &&
                map[new_y - 1][new_x - 2][0] == ' ' &&
                can_move(new_y, new_x - 2, player2))
            {
                new_x--;
                player1->direction = LEFT;
                moved_p1 = true;
            }
            break;

        case KEY_RIGHT:
            if (new_x + 1 < map_size.width - 1 &&
                map[new_y - 1][new_x + 2][0] == ' ' &&
                can_move(new_y, new_x + 2, player2))
            {
                new_x++;
                player1->direction = RIGHT;
                moved_p1 = true;
            }
            break;

        case '\n':
            for (int i = 0; i < 10; i++)
            {
                if (!bullets[i].active)
                {
                    bullets[i] = (Bullet){player1->x + 1, player1->y, player1->direction, true, 1};
                    break;
                }
            }
            break;

        case SHOOT_KEY: // SHOOOOOOOOTTTTTTT
            for (int i = 0; i < 10; i++)
            {
                if (!bullets[i].active)
                {
                    bullets[i] = (Bullet){player2->x + 1, player2->y, player2->direction, true, 2};
                    break;
                }
            }
            break;
        }

        if (moved_p1) {
            player1->x = new_x;
            player1->y = new_y;
            last_action_player1 = time(NULL);
        }

        if (moved_p2) {
            player2->x = new_x_2;
            player2->y = new_y_2;
            last_action_player2 = time(NULL);
        }

        process_bullets(win, bullets, player1, player2, map_size, map, &wins_count, mapCursor);
        
        draw_tank(win, player1->y, player1->x, player1->direction, player1->no_action, player1->color);
        draw_tank(win, player2->y, player2->x, player2->direction, player2->no_action, player2->color);
        wrefresh(win);
        nanosleeps_for(0.02);
    }
}
