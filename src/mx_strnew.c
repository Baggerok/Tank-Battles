#include "../inc/maps.h"

char *mx_strnew(const int size) {
    char* string;

    if (size <= 0)
        return NULL;

    string = malloc(size + 1);
    for (int i = 0; i <= size; i++) {
        string[i] = '\0';
    }
    return string;
}
