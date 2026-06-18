#include "../inc/maps.h"

char *mx_file_to_str(const char *filename) {
    if (!filename)
        return NULL;
    int fd = open(filename, O_RDONLY);

    if (fd < 0)
        return NULL;
    char buff[1024];
    int bytes_read;
    int total_size = 0;
    char *string = NULL;

    while ((bytes_read = read(fd, buff, sizeof(buff))) > 0) {
        char *new_string = realloc(string, total_size + bytes_read + 1);
        if (!new_string) {
            free(string);
            close(fd);
            return NULL;
        }
        string = new_string;

        for (int i = 0; i < bytes_read; i++)
            string[total_size + i] = buff[i];
        total_size += bytes_read;
        string[total_size] = '\0';
    }
    close(fd);
    if (bytes_read < 0) {
        free(string);
        return NULL;
    }
    return string;
}
