#include "../inc/maps.h"

int mx_count_words(const char *str, char delimiter) {
    int count = 0;
    bool word = false;

    while (*str) {
        if (*str != delimiter && word == false) {
            word = true;
            count++;
        } else if (*str == delimiter) {
            word = false;
        }
        str++;
    }
    return count;
}
