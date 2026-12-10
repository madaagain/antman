/*
** EPITECH PROJECT, 2026
** antman
** File description:
** Growable byte buffer
*/

#include <stdlib.h>
#include "buffer.h"

int buffer_reserve(buffer_t *buffer, size_t needed)
{
    size_t capacity = buffer->capacity ? buffer->capacity : MIN_CAPACITY;
    uint8_t *data = NULL;

    while (capacity < needed)
        capacity *= 2;
    if (capacity == buffer->capacity)
        return 0;
    data = malloc(capacity);
    if (data == NULL)
        return -1;
    copy_bytes(data, buffer->data, buffer->size);
    free(buffer->data);
    buffer->data = data;
    buffer->capacity = capacity;
    return 0;
}

int buffer_push(buffer_t *buffer, uint8_t byte)
{
    if (buffer->size >= buffer->capacity
        && buffer_reserve(buffer, buffer->size + 1) < 0)
        return -1;
    buffer->data[buffer->size] = byte;
    buffer->size++;
    return 0;
}

int buffer_append(buffer_t *buffer, const uint8_t *source, size_t length)
{
    if (buffer_reserve(buffer, buffer->size + length) < 0)
        return -1;
    copy_bytes(buffer->data + buffer->size, source, length);
    buffer->size += length;
    return 0;
}

void buffer_free(buffer_t *buffer)
{
    free(buffer->data);
    buffer->data = NULL;
    buffer->size = 0;
    buffer->capacity = 0;
}

int are_buffers_equal(const buffer_t *first, const buffer_t *second)
{
    if (first->size != second->size)
        return 0;
    for (size_t i = 0; i < first->size; i++) {
        if (first->data[i] != second->data[i])
            return 0;
    }
    return 1;
}
