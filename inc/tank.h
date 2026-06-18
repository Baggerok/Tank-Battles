#pragma once

#define _POSIX_C_SOURCE 200809L
#define MAX_ROUNDS 5
#define MAX_BULLETS 3

#include "../inc/maps.h"
#include <ncurses.h>
#include <unistd.h>
#include <stdbool.h>
#include <time.h>

#include "minilibmx.h"
#include "player.h"

typedef struct {
    int x, y;
    int direction;
    bool no_action;
    int color;
} Tank;

typedef struct {
    int x, y;
    int direction;
    bool active;
    int shooter;
} Bullet;

typedef enum {
    UP,
    DOWN,
    LEFT,
    RIGHT,
    NO_ACT
} Direction;

#define TANK_WIDTH  3
#define TANK_HEIGHT 1
#define NO_ACTION_TIME 4
#define ESC_KEY 27
#define SHOOT_KEY ' '

void mx_tank_loop(WINDOW *win, t_sizes map_size, t_wins wins_count, int mapCursor);
void regularShoot(WINDOW *win, char ***map, int x, int y, int max_x, int max_y, Direction direction);
