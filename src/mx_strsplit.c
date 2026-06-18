#include "../inc/maps.h"

char **mx_strsplit(char const *s, char c) {
    if (!s) 
        return NULL;
    int word_count = mx_count_words(s, c);
    char **arr = (char **)malloc((word_count + 1) * 8);

    if (!arr) 
        return NULL;
    for (int i = 0; i < word_count; i++) {
        while (*s == c)
            s++;
        char *word_beggining = (char *)s;

        while (*s && *s != c)
            s++;
        arr[i] = mx_strnew(s - word_beggining);
        arr[i] = strncpy(arr[i], word_beggining, s - word_beggining);
    }
    arr[word_count] = NULL;
    return arr;
}
