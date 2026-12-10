/*
** EPITECH PROJECT, 2026
** antman
** File description:
** Hashed context table made of cache-line sized buckets
*/

#include "engine.h"

static const uint32_t INITIAL_COUNTER = 0x80000000;

static void reset_line(uint32_t *line, uint32_t hash)
{
    line[0] = hash;
    for (int i = 1; i < LINE_SLOTS; i++)
        line[i] = INITIAL_COUNTER;
}

int compute_table_bits(size_t size)
{
    int bits = MIN_TABLE_BITS;

    while (bits < MAX_TABLE_BITS && ((size_t)1 << bits) < size * 2)
        bits++;
    return bits;
}

int init_table(hash_table_t *table, int bits)
{
    size_t lines = (size_t)1 << bits;

    table->mask = lines - 1;
    table->slots = allocate_words(lines * LINE_SLOTS, INITIAL_COUNTER);
    return table->slots == NULL ? -1 : 0;
}

/*
** Each line holds a check tag followed by the 15 counters of a nibble.
** Two neighbouring lines are probed; on a miss the least used one is
** recycled for the new context.
*/
uint32_t *find_line(hash_table_t *table, uint32_t hash)
{
    size_t index = (size_t)(hash & table->mask) * LINE_SLOTS;
    uint32_t *first = table->slots + index;
    uint32_t *second = table->slots + (index ^ LINE_SLOTS);

    if (first[0] == hash)
        return first;
    if (second[0] == hash)
        return second;
    if ((second[1] & COUNTER_COUNT_MASK) < (first[1] & COUNTER_COUNT_MASK))
        first = second;
    reset_line(first, hash);
    return first;
}
