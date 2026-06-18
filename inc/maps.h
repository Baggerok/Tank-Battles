#ifndef MAPS_H
#define MAPS_H

#include <stdbool.h>

#include <stdlib.h>

#include <unistd.h>

#include <fcntl.h>

#include <limits.h>

#include <string.h>

#define MAPS_COUNT 8
#define WIDTH 62
#define HEIGHT 20

typedef struct s_sizes {
    int width;
    int height;
} t_sizes;

char ** mx_parse_instruction (void);

char*** mx_parse_map (int map_index);

char *mx_file_to_str(const char *filename);

char **mx_strsplit(char const *s, char c);

int mx_count_words(const char *str, char delimiter);

char *mx_strnew(const int size);

#endif
