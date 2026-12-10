/*
** EPITECH PROJECT, 2026
** antman
** File description:
** Codes the P3 separators while rebuilding the original text
*/

#include "models.h"

static int emit_separator_byte(separator_state_t *state,
    const p3_layout_t *layout, buffer_t *out, int byte)
{
    if (byte == SEPARATOR_END)
        return 0;
    if (out->size >= layout->original_size || buffer_push(out, byte) < 0)
        return -1;
    advance_separator(state, byte);
    return 0;
}

static int code_one_separator(engine_t *engine, separator_state_t *state,
    const p3_layout_t *layout, buffer_t *out)
{
    const uint8_t *source = layout->source ? layout->separators.data : NULL;
    int byte = -1;

    state->position = 0;
    state->next_length = 0;
    if (state->token < layout->sample_count)
        state->next_length = count_digits(layout->samples.data[state->token]);
    while (byte != SEPARATOR_END) {
        compute_separator_context(state, engine->history, &engine->context);
        byte = code_byte(engine, source ? source[engine->history->size] : 0);
        if (byte < 0 || emit_separator_byte(state, layout, out, byte) < 0)
            return -1;
    }
    return 0;
}

static int emit_sample(separator_state_t *state, const p3_layout_t *layout,
    buffer_t *out)
{
    int value = layout->samples.data[state->token];

    state->column += count_digits(value);
    state->line_tokens++;
    return append_number(out, value);
}

/*
** Separator i is the text found before sample i; one more trailing
** separator ends the file.
*/
int code_separators(engine_t *engine, const p3_layout_t *layout,
    buffer_t *out)
{
    separator_state_t state;
    buffer_t history = {0};
    int status = 0;

    start_separator_state(&state, layout, out);
    begin_stream(engine, &history, STREAM_SEPARATORS);
    while (status == 0 && state.token <= layout->sample_count) {
        status = code_one_separator(engine, &state, layout, out);
        if (status == 0 && state.token < layout->sample_count)
            status = emit_sample(&state, layout, out);
        state.token++;
    }
    buffer_free(&history);
    return status;
}
