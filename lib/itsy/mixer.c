/*
** EPITECH PROJECT, 2026
** antman
** File description:
** Gated linear mixer trained online in the logistic domain
*/

#include "engine.h"

int init_mixer(mixer_t *mixer, size_t nb_sets, int rate)
{
    mixer->weights = allocate_ints(nb_sets * NB_INPUTS, INITIAL_WEIGHT);
    mixer->selected = mixer->weights;
    mixer->output = 0;
    mixer->rate = rate;
    return mixer->weights == NULL ? -1 : 0;
}

int compute_mixer(mixer_t *mixer, const int *inputs, size_t set)
{
    int64_t sum = 0;

    mixer->selected = mixer->weights + set * NB_INPUTS;
    for (int i = 0; i < NB_INPUTS; i++)
        sum += (int64_t)inputs[i] * mixer->selected[i];
    sum >>= WEIGHT_SHIFT;
    if (sum > STRETCH_MAX)
        sum = STRETCH_MAX;
    if (sum < -STRETCH_MAX)
        sum = -STRETCH_MAX;
    mixer->output = (int)sum;
    return mixer->output;
}

void train_mixer(mixer_t *mixer, const int *inputs, int bit)
{
    int error = ((bit << 12) - squash(mixer->output)) * mixer->rate;

    for (int i = 0; i < NB_INPUTS; i++)
        mixer->selected[i] += (inputs[i] * error) >> 14;
}
