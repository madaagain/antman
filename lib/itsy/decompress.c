/*
** EPITECH PROJECT, 2026
** antman
** File description:
** Container decoding: dispatches on the method byte
*/

#include "itsy.h"

static int decompress_text(reader_t *reader, size_t size, int method,
    buffer_t *output)
{
    session_t session;
    buffer_t history = {0};
    int status = -1;

    clear_session(&session);
    if (buffer_reserve(&history, size) == 0
        && open_session(&session, size, NULL, reader) == 0
        && prime_engine(&session.engine, method, &history) == 0)
        status = code_text(&session.engine, NULL, &history, size);
    if (status == 0)
        status = buffer_append(output, history.data + history.size - size,
            size);
    close_session(&session);
    buffer_free(&history);
    return status;
}

int decompress_data(const buffer_t *input, int type, buffer_t *output)
{
    reader_t reader = {input->data, input->size, 1};
    uint64_t size = 0;

    (void)type;
    if (input->size == 0)
        return 0;
    if (input->data[0] == METHOD_STORED)
        return buffer_append(output, input->data + 1, input->size - 1);
    if (read_varint(&reader, &size) < 0)
        return -1;
    if (input->data[0] == METHOD_P3)
        return decompress_p3(&reader, size, output);
    if (input->data[0] < METHOD_TEXT || input->data[0] > METHOD_HTML)
        return -1;
    return decompress_text(&reader, size, input->data[0], output);
}
