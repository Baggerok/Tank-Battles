#ifndef PLAYER_H
#define PLAYER_H
/*

#define SPAWN_TRIES 999
#define POWER_UP_RESPAWN_DELAY 30
#define POWER_UP_LIFETIME 15
#define RELOAD_DELAY 3
#define SHOOT_TYPE_DURATION 20

#define MAX_HP 3
#define MAX_AMMO 5

#define MAX_POWER_UPS 25

*/

#include <time.h>
#include <ncurses.h>
#include <stdbool.h>
#include <stdlib.h>

typedef enum
{
    ALIVE,
    DEAD
} t_player_status;

typedef enum
{
    HEALTH,    
    AMMO,          
    INVINCIBLE,
    SHOOT_TYPE   
} t_power_up_type;

typedef enum {
    TRIPLE_SHOOT,
    POWER_SHOOT,
    REGULAR_SHOOT
} t_shooting_type;

typedef struct s_player
{   
    int x;
    int y;

    int hp;
    t_player_status state;  

    int ammo;   
    time_t reload_time;

    bool invincible;
    time_t invincible_end_time;
    
    t_shooting_type shooting_type;
    time_t shooting_type_end_time;
} t_player;

typedef struct s_wins
{
    int player_one;
    int player_two;
} t_wins;


// ROAD MAP ON 2025-2026-2027 PLEASE SUPPORT US ON PATREON :pray: :pray: :pray: 
/* 
typedef struct power_up
{
    int x;
    int y;       

    t_power_up_type type; 
    time_t spawn_time;
    bool permanent;
} t_power_up;

void take_damage(t_player *player) {
    if (!player || player->invincible) 
        return;

    if (player->hp > 0) {
        player->hp--;
    }

    if (player->hp == 0) {
        player->state = DEAD;
    }
}

char get_power_up_symbol(t_power_up_type type) {
    switch (type) {
        case HEALTH: return '+';
        case AMMO: return '&';
        case INVINCIBLE: return '@';
        case SHOOT_TYPE: return '?';
        default: return ' ';
    }
}

void apply_power_up(t_player *player, t_power_up *power_up) {
    if (!player || !power_up) 
        return;

    switch (power_up->type) {
        case HEALTH:
            if (player->hp < MAX_HP)
                player->hp++;
            break;
        case AMMO:
            if (player->ammo < MAX_AMMO)
                player->ammo++;
            break;
        case INVINCIBLE:
            player->invincible = true;
            player->invincible_end_time = time(NULL) + 8;
            break;
        case SHOOT_TYPE:
            player->shooting_type = (t_shooting_type)(rand() % 2);
            player->shooting_type_end_time = time(NULL) + SHOOT_TYPE_DURATION;
            break;
    }

    power_up->spawn_time = time(NULL) + POWER_UP_RESPAWN_DELAY;
}

void update_player(t_player *player) {
    if (!player) return;

    time_t now = time(NULL);

    if (player->reload_time && now >= player->reload_time) {
        player->reload_time = 0; 
    }

    if (player->invincible && now >= player->invincible_end_time) {
        player->invincible = false;
    }

    if (now >= player->shooting_type_end_time) {
        player->shooting_type = REGULAR_SHOOT;
    }
}

void spawn_power_up(t_power_up power_ups[MAX_POWER_UPS], char map[20][62]) {
    for (int index = 0; index < MAX_POWER_UPS; index++) {
        if (power_ups[index].spawn_time != 0) 
            continue; 

        int new_x;
        int new_y;
        int attempts = SPAWN_TRIES;
        while (attempts--) {
            new_x = rand() % 20;
            new_y = rand() % 62;
            
            if (map[new_x][new_y] != ' ') 
                continue;  
            
            bool occupied = false;
            for (int mark = 0; mark < MAX_POWER_UPS; mark++) {
                if (power_ups[mark].x == new_x && power_ups[mark].y == new_y) {
                    occupied = true;
                    break;
                }
            }
            if (occupied) 
                continue;
            
            power_ups[index].x = new_x;
            power_ups[index].y = new_y;
            power_ups[index].type = (t_power_up_type)(rand() % 4);
            power_ups[index].spawn_time = time(NULL);
            power_ups[index].permanent = rand() % 2;

            map[new_x][new_y] = get_power_up_symbol(power_ups[index].type);
            return;
        }
    }
}

void render_power_ups(t_power_up power_ups[MAX_POWER_UPS], char map[20][62]) {
    for (int index = 0; index < MAX_POWER_UPS; index++) {
        if (power_ups[index].spawn_time != 0) {
            map[power_ups[index].x][power_ups[index].y] = get_power_up_symbol(power_ups[index].type);
        }
    }
}

void check_power_up_pickup(t_player *player, t_power_up power_ups[MAX_POWER_UPS], char map[20][62]) {
    if (!player) 
        return;

    for (int index = 0; index < MAX_POWER_UPS; index++) {
        if (power_ups[index].spawn_time == 0) 
            continue;

        if (player->x == power_ups[index].x && player->y == power_ups[index].y) {
            apply_power_up(player, &power_ups[index]);

            map[power_ups[index].x][power_ups[index].y] = ' ';

            power_ups[index].spawn_time = power_ups[index].permanent ? time(NULL) : 0;
        }
    }
}

void update_power_ups(t_power_up power_ups[MAX_POWER_UPS], char map[20][62]) {
    time_t now = time(NULL);
    for (int index = 0; index < MAX_POWER_UPS; index++) {
        if (power_ups[index].spawn_time == 0 || power_ups[index].permanent) 
            continue;

        if (now - power_ups[index].spawn_time >= POWER_UP_LIFETIME) {
            map[power_ups[index].x][power_ups[index].y] = ' ';
            power_ups[index].spawn_time = 0;
        }
    }
}

*/
/*
How I see our program:

1. in our main we initialize array with power ups limit
---main.c---
/code ncurses base/
    char map[20][62] = {0};  
    t_power_up power_ups[MAX_POWER_UPS] = {0};
    t_player player1 = {spawn_x, spawn_y, MAX_HP, ALIVE, MAX_AMMO, 0, false, 0, REGULAR_SHOOT, 0};
    t_player player2 = {spawn_x, spawn_y, MAX_HP, ALIVE, MAX_AMMO, 0, false, 0, REGULAR_SHOOT, 0};

    maybe after all prepare staff we use some flag like "bool game_is_running" and move to stage '2'
------

2. We definitely need a while loop - game_is_running, where game will work with fps, movement and all staff 
------
// We on the map already so we use functions in loop:
    2.0 FPS works from the start (may be)
    2.1 Spawn power up
    2.2 Update power up
    2.3 render power up
    2.4 Check if player picked up power up
    2.5 Update player
    2.6 Check player status
    2.7 Render our map, players, movement
    2.8 end game if someone dead

*/ 

#endif
