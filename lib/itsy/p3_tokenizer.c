/*
** EPITECH PROJECT, 2026
** antman
** File description:
** P3 layout: splits a body into a sample stream and a separator stream
*/

#include "models.h"

static int is_canonical(const uint8_t *digits, int length, size_t value)
{
    if (length < 0 || value > MAX_SAMPLE)
        return 0;
    return length == 1 || digits[0] != '0';
}

static int scan_token(const buffer_t *input, p3_layout_t *layout,
    size_t *position)
{
    size_t start = *position;
    size_t value;
    int length;

    if (!is_digit(input->data[start])) {
        (*position)++;
        return buffer_push(&layout->separators, input->data[start]);
    }
    length = read_number(input->data, input->size, position, &value);
    if (!is_canonical(input->data + start, length, value))
        return -1;
    if (buffer_push(&layout->separators, SEPARATOR_END) < 0)
        return -1;
    return buffer_push(&layout->samples, value);
}

/*
** Fails (returns -1) when the file cannot be rebuilt from 8-bit samples,
** in which case the caller falls back to the generic text model.
*/
int tokenize_p3(const buffer_t *input, p3_layout_t *layout)
{
    size_t width;
    size_t position;

    layout->source = input->data;
    layout->original_size = input->size;
    if (parse_p3_header(input->data, input->size, &position, &width) < 0
        || buffer_reserve(&layout->samples, input->size / 2) < 0
        || buffer_reserve(&layout->separators, input->size) < 0)
        return -1;
    layout->header_size = position;
    layout->stride = width * CHANNELS;
    while (position < input->size) {
        if (scan_token(input, layout, &position) < 0)
            return -1;
    }
    layout->sample_count = layout->samples.size;
    return buffer_push(&layout->separators, SEPARATOR_END);
}

/*
** Reads the sizes stored by the encoder and checks they are plausible.
*/
int read_layout_counts(reader_t *reader, size_t size, p3_layout_t *layout)
{
    uint64_t header_size = 0;
    uint64_t sample_count = 0;

    if (read_varint(reader, &header_size) < 0
        || read_varint(reader, &sample_count) < 0
        || header_size > size || sample_count > size)
        return -1;
    layout->original_size = size;
    layout->header_size = header_size;
    layout->sample_count = sample_count;
    return 0;
}

void free_layout(p3_layout_t *layout)
{
    buffer_free(&layout->samples);
    buffer_free(&layout->separators);
}
