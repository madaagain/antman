/*
** EPITECH PROJECT, 2026
** antman
** File description:
** Adaptive probability maps (secondary symbol estimation)
*/

#include "engine.h"

int init_apm(apm_t *apm, size_t nb_contexts)
{
    uint16_t row[APM_STEPS];

    apm->index = 0;
    apm->table = allocate_halves(nb_contexts * APM_STEPS);
    if (apm->table == NULL)
        return -1;
    for (int i = 0; i < APM_STEPS; i++)
        row[i] = squash((i - APM_STEPS / 2) * 128) * 16;
    for (size_t i = 0; i < nb_contexts * APM_STEPS; i++)
        apm->table[i] = row[i % APM_STEPS];
    return 0;
}

/*
** Interpolates between the two buckets surrounding the input probability.
*/
int refine_probability(apm_t *apm, int probability, size_t context,
    const logistic_t *math)
{
    int position = math->stretch[probability] + STRETCH_MAX + 1;
    int step = position >> 7;
    int weight = position & 127;
    const uint16_t *row = apm->table + context * APM_STEPS;

    apm->index = context * APM_STEPS + step + (weight >> 6);
    return (row[step] * (128 - weight) + row[step + 1] * weight) >> 11;
}

void update_apm(apm_t *apm, int bit)
{
    int target = (bit << 16) + (bit << APM_RATE) - bit - bit;
    int value = apm->table[apm->index];

    apm->table[apm->index] = value + ((target - value) >> APM_RATE);
}
