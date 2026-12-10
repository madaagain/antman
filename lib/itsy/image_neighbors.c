/*
** EPITECH PROJECT, 2026
** antman
** File description:
** Spatial and inter-channel neighbourhood of the next P3 sample
*/

#include "models.h"

static int fetch_sample(const buffer_t *history, size_t back)
{
    if (back == 0 || back > history->size)
        return 0;
    return history->data[history->size - back];
}

static int fetch_error(const buffer_t *residuals, size_t back)
{
    return get_signed_error(fetch_sample(residuals, back));
}

static void gather_errors(const buffer_t *residuals, size_t stride,
    neighbors_t *near)
{
    near->error_west = fetch_error(residuals, CHANNELS);
    near->error_north = fetch_error(residuals, stride);
    near->error_north_west = fetch_error(residuals, stride + CHANNELS);
    near->error_north_east = fetch_error(residuals, stride - CHANNELS);
    near->error_previous = 0;
    if (near->channel > 0)
        near->error_previous = fetch_error(residuals, 1);
}

void gather_neighbors(const image_state_t *state, neighbors_t *near)
{
    const buffer_t *values = state->values;
    size_t stride = state->stride;

    near->channel = values->size % CHANNELS;
    near->west = fetch_sample(values, CHANNELS);
    near->north = fetch_sample(values, stride);
    near->north_west = fetch_sample(values, stride + CHANNELS);
    near->north_east = fetch_sample(values, stride - CHANNELS);
    near->west_west = fetch_sample(values, CHANNELS * 2);
    near->north_north = fetch_sample(values, stride * 2);
    near->previous = 0;
    near->previous_west = 0;
    near->previous_north = 0;
    gather_errors(state->residuals, stride, near);
    if (near->channel == 0)
        return;
    near->previous = fetch_sample(values, 1);
    near->previous_west = fetch_sample(values, CHANNELS + 1);
    near->previous_north = fetch_sample(values, stride + 1);
}

int clamp_sample(int value)
{
    if (value < 0)
        return 0;
    if (value > MAX_SAMPLE)
        return MAX_SAMPLE;
    return value;
}
