/*
** EPITECH PROJECT, 2026
** antman
** File description:
** Logistic domain helpers and adaptive probability counters
*/

#include "engine.h"

static const int16_t SQUASH_POINTS[APM_STEPS] = {
    1, 2, 3, 6, 10, 16, 27, 45, 73, 120, 194, 310, 488, 747, 1101,
    1546, 2047, 2549, 2994, 3348, 3607, 3785, 3901, 3975, 4022,
    4050, 4068, 4079, 4085, 4089, 4092, 4093, 4094
};

static const uint32_t COUNT_FREE_MASK = 0xfffffc00;

/*
** Maps a log-odds value (scaled by 256) to a 12-bit probability.
*/
int squash(int value)
{
    int weight;
    int index;

    if (value > STRETCH_MAX)
        return PROBABILITY_MAX;
    if (value < -STRETCH_MAX)
        return 0;
    weight = value & 127;
    index = (value >> 7) + 16;
    return (SQUASH_POINTS[index] * (128 - weight)
        + SQUASH_POINTS[index + 1] * weight + 64) >> 7;
}

/*
** Builds the inverse of squash and the counter learning rates.
*/
void init_logistic(logistic_t *math)
{
    int previous = 0;
    int value;

    for (int x = -STRETCH_MAX; x <= STRETCH_MAX; x++) {
        value = squash(x);
        for (int i = previous; i <= value; i++)
            math->stretch[i] = x;
        previous = value + 1;
    }
    for (int i = previous; i < PROBABILITY_RANGE; i++)
        math->stretch[i] = STRETCH_MAX;
    for (int i = 0; i < RATE_TABLE_SIZE; i++)
        math->rate[i] = RATE_SCALE / (i + i + 3);
}

/*
** A counter packs a 22-bit probability with a 10-bit hit count.
** The learning rate decreases as 1 / (count + 1.5) until the limit.
*/
void update_counter(uint32_t *counter, int bit, const logistic_t *math)
{
    uint32_t count = *counter & COUNTER_COUNT_MASK;
    int32_t probability = *counter >> 10;
    int64_t delta = ((bit << 22) - probability) >> 3;

    if (count < COUNTER_LIMIT)
        *counter += 1;
    *counter += (uint32_t)(delta * math->rate[count]) & COUNT_FREE_MASK;
}
