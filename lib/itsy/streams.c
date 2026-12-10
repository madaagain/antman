/*
** EPITECH PROJECT, 2026
** antman
** File description:
** Symmetric stream coders: the same code encodes (source given)
** and decodes (source NULL)
*/

#include "models.h"

/*
** Codes `size` more bytes of text, appended to `history`.
*/
int code_text(engine_t *engine, const uint8_t *source, buffer_t *history,
    size_t size)
{
    text_state_t state = {0, 0};
    size_t start = history->size;
    int byte;

    engine->history = history;
    while (history->size < start + size) {
        compute_text_context(&state, history, &engine->context);
        byte = code_byte(engine, source ? source[history->size - start] : 0);
        if (byte < 0)
            return -1;
        update_text_state(&state, byte);
    }
    return 0;
}

static int code_one_sample(engine_t *engine, image_state_t *state,
    const uint8_t *source, buffer_t *values)
{
    int prediction = compute_sample_context(state, &engine->context);
    int code = 0;

    if (source != NULL)
        code = map_residual(source[values->size], prediction);
    code = code_byte(engine, code);
    if (code < 0)
        return -1;
    return buffer_push(values, unmap_residual(code, prediction));
}

/*
** The engine codes residuals; `values` receives the rebuilt samples.
*/
int code_samples(engine_t *engine, const p3_layout_t *layout,
    const uint8_t *source, buffer_t *values)
{
    buffer_t residuals = {0};
    image_state_t state = {layout->stride, values, &residuals};
    int status = buffer_reserve(&residuals, layout->sample_count);

    begin_stream(engine, &residuals, STREAM_SAMPLES);
    while (status == 0 && values->size < layout->sample_count)
        status = code_one_sample(engine, &state, source, values);
    buffer_free(&residuals);
    return status;
}

int count_digits(int value)
{
    if (value < 10)
        return 1;
    if (value < 100)
        return 2;
    return 3;
}

int append_number(buffer_t *out, int value)
{
    if (value >= 100 && buffer_push(out, '0' + value / 100) < 0)
        return -1;
    if (value >= 10 && buffer_push(out, '0' + value / 10 % 10) < 0)
        return -1;
    return buffer_push(out, '0' + value % 10);
}
