/*
** EPITECH PROJECT, 2026
** antman
** File description:
** Raw memory helpers (the C library is off limits)
*/

#include <stdlib.h>
#include "buffer.h"

void copy_bytes(uint8_t *destination, const uint8_t *source, size_t length)
{
    for (size_t i = 0; i < length; i++)
        destination[i] = source[i];
}

void fill_words(uint32_t *words, size_t count, uint32_t value)
{
    for (size_t i = 0; i < count; i++)
        words[i] = value;
}

uint32_t *allocate_words(size_t count, uint32_t value)
{
    uint32_t *words = malloc(count * sizeof(uint32_t));

    if (words != NULL)
        fill_words(words, count, value);
    return words;
}

int32_t *allocate_ints(size_t count, int32_t value)
{
    int32_t *ints = malloc(count * sizeof(int32_t));

    if (ints == NULL)
        return NULL;
    for (size_t i = 0; i < count; i++)
        ints[i] = value;
    return ints;
}

uint16_t *allocate_halves(size_t count)
{
    return malloc(count * sizeof(uint16_t));
}
