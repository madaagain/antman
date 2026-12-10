/*
** EPITECH PROJECT, 2026
** antman
** File description:
** Variable length integers for the container header
*/

#include "buffer.h"

int write_varint(buffer_t *buffer, uint64_t value)
{
    while (value > VARINT_MASK) {
        if (buffer_push(buffer, (value & VARINT_MASK) | VARINT_MORE) < 0)
            return -1;
        value >>= VARINT_BITS;
    }
    return buffer_push(buffer, value);
}

int read_varint(reader_t *reader, uint64_t *value)
{
    int shift = 0;
    int byte = VARINT_MORE;

    *value = 0;
    while (byte & VARINT_MORE) {
        byte = read_byte(reader);
        if (byte < 0 || shift > VARINT_MAX_SHIFT)
            return -1;
        *value |= (uint64_t)(byte & VARINT_MASK) << shift;
        shift += VARINT_BITS;
    }
    return 0;
}

int read_byte(reader_t *reader)
{
    if (reader->position >= reader->size)
        return -1;
    reader->position++;
    return reader->data[reader->position - 1];
}

int read_padded_byte(reader_t *reader)
{
    int byte = read_byte(reader);

    return byte < 0 ? PADDING_BYTE : byte;
}
