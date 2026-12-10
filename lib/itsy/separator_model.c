/*
** EPITECH PROJECT, 2026
** antman
** File description:
** Separator model: predicts the layout (spaces, newlines) of a P3 file
*/

#include "models.h"

static int cap_value(size_t value, size_t limit)
{
    return value < limit ? (int)value : (int)limit;
}

void compute_separator_context(const separator_state_t *state,
    const buffer_t *history, model_context_t *context)
{
    uint32_t recent = read_tail(history, 0);
    uint32_t base = hash_combine(SEPARATOR_SEED, state->position);
    uint32_t *hashes = context->hashes;
    size_t channel = state->token % CHANNELS;

    hashes[0] = hash_combine(base, state->column);
    hashes[1] = hash_combine(base + 1, state->column + state->next_length);
    hashes[2] = hash_combine(base + 2, recent & 0xffff);
    hashes[3] = hash_combine(SEPARATOR_SEED + 3, recent);
    hashes[4] = hash_combine(hash_combine(base + 4, channel), recent & 0xff);
    hashes[5] = hash_combine(hash_combine(base + 5, state->line_tokens),
        recent & 0xff);
    hashes[6] = hash_combine(hash_combine(base + 6, state->next_length),
        recent & 0xff);
    hashes[7] = hash_combine(base + 7, state->token % state->stride);
    context->selector = cap_value(state->position, 7) * 32
        + state->next_length * 8 + channel;
    context->apm_context = cap_value(state->column, 255);
}

void start_separator_state(separator_state_t *state,
    const p3_layout_t *layout, const buffer_t *out)
{
    size_t column = 0;

    while (column < out->size && out->data[out->size - column - 1] != '\n')
        column++;
    state->column = column;
    state->token = 0;
    state->line_tokens = 0;
    state->stride = layout->stride;
    state->next_length = 0;
    state->position = 0;
}

void advance_separator(separator_state_t *state, int byte)
{
    state->position++;
    if (byte == '\n') {
        state->column = 0;
        state->line_tokens = 0;
        return;
    }
    state->column++;
}
