/*
** EPITECH PROJECT, 2026
** antman
** File description:
** Whole-file reading and safe writing with raw system calls
*/

#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#include "buffer.h"

static int read_all(int fd, buffer_t *buffer)
{
    ssize_t got = 1;

    while (got > 0) {
        if (buffer_reserve(buffer, buffer->size + READ_CHUNK) < 0)
            return -1;
        got = read(fd, buffer->data + buffer->size,
            buffer->capacity - buffer->size);
        if (got > 0)
            buffer->size += got;
    }
    return got < 0 ? -1 : 0;
}

int read_file(const char *path, buffer_t *buffer)
{
    struct stat info;
    int fd;
    int status;

    if (stat(path, &info) < 0 || S_ISDIR(info.st_mode))
        return -1;
    if (buffer_reserve(buffer, info.st_size + READ_CHUNK) < 0)
        return -1;
    fd = open(path, O_RDONLY);
    if (fd < 0)
        return -1;
    status = read_all(fd, buffer);
    close(fd);
    return status;
}

int write_all(int fd, const uint8_t *data, size_t size)
{
    size_t done = 0;
    ssize_t written;

    while (done < size) {
        written = write(fd, data + done, size - done);
        if (written <= 0)
            return -1;
        done += written;
    }
    return 0;
}

size_t get_string_length(const char *string)
{
    size_t length = 0;

    while (string[length] != '\0')
        length++;
    return length;
}

int print_error(const char *program, const char *message)
{
    write_all(STDERR_FILENO, (const uint8_t *)program,
        get_string_length(program));
    write_all(STDERR_FILENO, (const uint8_t *)": ", 2);
    write_all(STDERR_FILENO, (const uint8_t *)message,
        get_string_length(message));
    write_all(STDERR_FILENO, (const uint8_t *)"\n", 1);
    return -1;
}
