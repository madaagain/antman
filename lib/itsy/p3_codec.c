/*
** EPITECH PROJECT, 2026
** antman
** File description:
** P3 method: header as text, samples with the image model, then the
** separators while the original file is rebuilt
*/

#include "itsy.h"

static int code_p3_samples(engine_t *engine, p3_layout_t *layout)
{
    buffer_t history = {0};
    const uint8_t *source = layout->source ? layout->samples.data : NULL;

    if (buffer_reserve(&history, layout->sample_count) < 0
        || code_samples(engine, layout, source, &history) < 0) {
        buffer_free(&history);
        return -1;
    }
    buffer_free(&layout->samples);
    layout->samples = history;
    return 0;
}

static int run_p3_streams(engine_t *engine, p3_layout_t *layout,
    buffer_t *out)
{
    size_t end = 0;
    size_t width = 0;

    begin_stream(engine, out, STREAM_TEXT);
    if (code_text(engine, layout->source, out, layout->header_size) < 0
        || parse_p3_header(out->data, out->size, &end, &width) < 0
        || end != layout->header_size)
        return -1;
    layout->stride = width * CHANNELS;
    if (code_p3_samples(engine, layout) < 0)
        return -1;
    return code_separators(engine, layout, out);
}

static int encode_layout(const buffer_t *input, p3_layout_t *layout,
    buffer_t *output)
{
    session_t session;
    buffer_t rebuilt = {0};
    int status = -1;

    clear_session(&session);
    if (buffer_push(output, METHOD_P3) == 0
        && write_varint(output, input->size) == 0
        && write_varint(output, layout->header_size) == 0
        && write_varint(output, layout->sample_count) == 0
        && buffer_reserve(&rebuilt, input->size) == 0
        && open_session(&session, input->size, output, NULL) == 0)
        status = run_p3_streams(&session.engine, layout, &rebuilt);
    if (status == 0)
        status = flush_encoder(&session.coder);
    if (status == 0 && !are_buffers_equal(&rebuilt, input))
        status = -1;
    close_session(&session);
    buffer_free(&rebuilt);
    return status;
}

int compress_p3(const buffer_t *input, buffer_t *output)
{
    p3_layout_t layout = {0};
    int status = -1;

    if (tokenize_p3(input, &layout) == 0)
        status = encode_layout(input, &layout, output);
    free_layout(&layout);
    return status;
}

int decompress_p3(reader_t *reader, size_t size, buffer_t *output)
{
    p3_layout_t layout = {0};
    session_t session;
    int status = -1;

    clear_session(&session);
    if (read_layout_counts(reader, size, &layout) == 0
        && buffer_reserve(output, size) == 0
        && open_session(&session, size, NULL, reader) == 0)
        status = run_p3_streams(&session.engine, &layout, output);
    if (status == 0 && output->size != size)
        status = -1;
    close_session(&session);
    free_layout(&layout);
    return status;
}
