/*
** EPITECH PROJECT, 2026
** antman
** File description:
** Bit level prediction of the match model
*/

#include "engine.h"

int get_match_state(const match_t *match)
{
    if (match->predicted < 0)
        return 0;
    if (match->length < MATCH_LONG)
        return 1;
    return 2;
}

int predict_match(match_t *match, int bit_position, const logistic_t *math)
{
    size_t bucket = match->length;

    match->counter = NULL;
    if (match->predicted < 0)
        return 0;
    if (bucket >= MATCH_BUCKETS)
        bucket = MATCH_BUCKETS - 1;
    match->expected = (match->predicted >> (7 - bit_position)) & 1;
    match->counter = &match->counters[bucket * 2 + match->expected];
    return math->stretch[*match->counter >> PROBABILITY_SHIFT];
}

void learn_match(match_t *match, int bit, const logistic_t *math)
{
    if (match->counter == NULL)
        return;
    update_counter(match->counter, bit, math);
    if (bit != match->expected) {
        match->length = 0;
        match->predicted = -1;
    }
}
