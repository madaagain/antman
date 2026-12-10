/*
** EPITECH PROJECT, 2026
** antman
** File description:
** Container: picks the best method and dispatches decompression
*/

#include "itsy.h"

static const int TEXT_METHODS[TYPE_PPM + 1] = {
    METHOD_TEXT, METHOD_LYRICS, METHOD_HTML, METHOD_TEXT
};

static int compress_text(const buffer_t *input, int method,
    buffer_t *output)
{
    session_t session;
    buffer_t history = {0};
    int status = -1;

    clear_session(&session);
    if (buffer_push(output, method) == 0
        && write_varint(output, input->size) == 0
        && buffer_reserve(&history, input->size) == 0
        && open_session(&session, input->size, output, NULL) == 0)
        status = prime_engine(&session.engine, method, &history);
    if (status == 0)
        status = code_text(&session.engine, input->data, &history,
            input->size);
    if (status == 0)
        status = flush_encoder(&session.coder);
    close_session(&session);
    buffer_free(&history);
    return status;
}

static int store_raw(const buffer_t *input, buffer_t *output)
{
    output->size = 0;
    if (buffer_push(output, METHOD_STORED) < 0)
        return -1;
    return buffer_append(output, input->data, input->size);
}

static void keep_smaller(buffer_t *best, buffer_t *candidate)
{
    buffer_t swap = *best;

    if (candidate->size == 0
        || (best->size > 0 && candidate->size >= best->size))
        return;
    *best = *candidate;
    *candidate = swap;
}

/*
** P3 images use the image method; small ones are also tried with the
** text method since the image model needs some data to learn.
*/
int compress_data(const buffer_t *input, int type, buffer_t *output)
{
    buffer_t image = {0};
    int status = 0;

    if (input->size == 0)
        return 0;
    if (type == TYPE_PPM && compress_p3(input, &image) < 0)
        image.size = 0;
    if (image.size == 0 || input->size <= TRY_BOTH_LIMIT)
        status = compress_text(input, TEXT_METHODS[type], output);
    if (status == 0 && image.size > 0)
        keep_smaller(output, &image);
    buffer_free(&image);
    if (status == 0 && output->size > input->size)
        status = store_raw(input, output);
    return status;
}
