/*
** EPITECH PROJECT, 2026
** antman
** File description:
** Hashing of contexts and access to the recent history
*/

#include "engine.h"

static const uint32_t HASH_PRIME_SEED = 0x9e3779b1;
static const uint32_t HASH_PRIME_MIX = 0x85ebca6b;
static const uint32_t HASH_PRIME_FINAL = 0xc2b2ae35;

uint32_t hash_combine(uint32_t seed, uint32_t value)
{
    uint32_t hash = seed * HASH_PRIME_SEED + value + 1;

    hash ^= hash >> 16;
    hash *= HASH_PRIME_MIX;
    hash ^= hash >> 13;
    hash *= HASH_PRIME_FINAL;
    hash ^= hash >> 16;
    return hash;
}

uint32_t hash_tail(const buffer_t *history, size_t length)
{
    uint32_t hash = 0;

    for (size_t i = 1; i <= length && i <= history->size; i++)
        hash = (hash + history->data[history->size - i] + 1)
            * HASH_PRIME_SEED;
    return hash ^ (hash >> 15);
}

/*
** Packs the 4 bytes preceding the last `skip` ones, newest in the low byte.
*/
uint32_t read_tail(const buffer_t *history, size_t skip)
{
    uint32_t tail = 0;

    for (size_t i = skip + 4; i > skip; i--) {
        tail <<= 8;
        if (i <= history->size)
            tail |= history->data[history->size - i];
    }
    return tail;
}
