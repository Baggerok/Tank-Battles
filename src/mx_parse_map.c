#include "../inc/maps.h"

char*** mx_parse_map (int map_index) {
    char* paths[MAPS_COUNT] = {"resource/map.csv", "resource/map2.csv", "resource/map3.csv",
                               "resource/map4.csv", "resource/map5.csv", "resource/map6.csv",
                               "resource/map7.csv", "resource/map8.csv"};
    char* raw_map = mx_file_to_str(paths[map_index]);
    char** array = mx_strsplit(raw_map, '\n');
    char***map = (char***)malloc(sizeof(char**) * HEIGHT);

    for (int i = 0; i < HEIGHT; i++)
        map[i] = mx_strsplit(array[i], ',');
    return map;
}

char ** mx_parse_instruction (void) {
    char* raw_inst = mx_file_to_str("resource/instuction.txt");
    char** array = mx_strsplit(raw_inst, '\n');
    return array;
}
