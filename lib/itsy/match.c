/*
** EPITECH PROJECT, 2026
** antman
** File description:
** Match model: finds the longest earlier repetition of the recent bytes
*/

#include "engine.h"

static const uint32_t INITIAL_COUNTER = 0x80000000;

int init_match(match_t *match, int bits)
{
    match->mask = ((uint32_t)1 << bits) - 1;
    match->positions = allocate_words((size_t)match->mask + 1, 0);
    for (int i = 0; i < MATCH_BUCKETS * 2; i++)
        match->counters[i] = INITIAL_COUNTER;
    reset_match(match, 1);
    return match->positions == NULL ? -1 : 0;
}

void reset_match(match_t *match, size_t min_length)
{
    if (match->positions != NULL)
        fill_words(match->positions, (size_t)match->mask + 1, 0);
    match->min_length = min_length;
    match->pointer = 0;
    match->length = 0;
    match->predicted = -1;
    match->expected = 0;
    match->counter = NULL;
}

static size_t measure_match(const buffer_t *history, size_t pointer)
{
    size_t length = 0;
    size_t end = history->size;

    while (length < MATCH_VERIFY && length < pointer
        && history->data[pointer - length - 1]
        == history->data[end - length - 1])
        length++;
    return length;
}

/*
** Called once per byte: extends the current match or looks a new one up.
*/
void update_match(match_t *match, const buffer_t *history)
{
    uint32_t hash;

    if (match->length > 0 && match->length < MATCH_LIMIT)
        match->length++;
    if (match->length > 0)
        match->pointer++;
    match->predicted = -1;
    if (history->size < match->min_length)
        return;
    hash = hash_tail(history, match->min_length) & match->mask;
    if (match->length == 0 && match->positions[hash] > 0) {
        match->pointer = match->positions[hash];
        match->length = measure_match(history, match->pointer);
    }
    match->positions[hash] = history->size;
    if (match->length > 0)
        match->predicted = history->data[match->pointer];
}
