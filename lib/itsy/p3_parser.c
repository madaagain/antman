/*
** EPITECH PROJECT, 2026
** antman
** File description:
** Lexical helpers and header parser for plain PPM (P3) images
*/

#include "models.h"

int is_digit(int character)
{
    return character >= '0' && character <= '9';
}

static int is_blank(int character)
{
    return character == ' ' || (character >= '\t' && character <= '\r');
}

static size_t skip_blanks(const uint8_t *data, size_t size, size_t position)
{
    while (position < size
        && (data[position] == '#' || is_blank(data[position]))) {
        if (data[position] != '#') {
            position++;
            continue;
        }
        while (position < size && data[position] != '\n')
            position++;
    }
    return position;
}

/*
** Reads a run of digits. Returns its length, or -1 when it is empty
** or too long to be a meaningful value.
*/
int read_number(const uint8_t *data, size_t size, size_t *position,
    size_t *value)
{
    size_t start = *position;

    *value = 0;
    while (*position < size && is_digit(data[*position])) {
        if (*position - start >= MAX_DIGITS)
            return -1;
        *value = *value * 10 + data[*position] - '0';
        (*position)++;
    }
    if (*position == start)
        return -1;
    return (int)(*position - start);
}

/*
** Parses "P3 <width> <height> <maxval>" (comments allowed) and returns
** the offset right after the maximum value.
*/
int parse_p3_header(const uint8_t *data, size_t size, size_t *end,
    size_t *width)
{
    size_t position = 2;
    size_t values[3] = {0, 0, 0};

    if (size < 2 || data[0] != 'P' || data[1] != '3')
        return -1;
    for (int i = 0; i < 3; i++) {
        position = skip_blanks(data, size, position);
        if (read_number(data, size, &position, &values[i]) < 0)
            return -1;
    }
    if (values[0] == 0)
        return -1;
    *end = position;
    *width = values[0];
    return 0;
}
