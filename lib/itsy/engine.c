/*
** EPITECH PROJECT, 2026
** antman
** File description:
** Engine life cycle and byte level coding
*/

#include <stdlib.h>
#include "engine.h"

static const size_t MATCH_MIN_LENGTHS[NB_STREAMS] = {6, 6, 8};

int init_engine(engine_t *engine, const logistic_t *math, coder_t *coder,
    size_t size)
{
    int bits = compute_table_bits(size);
    size_t byte_sets = NB_STREAMS * BYTE_CONTEXTS;

    engine->math = math;
    engine->coder = coder;
    engine->history = NULL;
    engine->stream = STREAM_TEXT;
    if (init_table(&engine->table, bits) < 0
        || init_match(&engine->match, bits) < 0
        || init_mixer(&engine->mixers[0], byte_sets, MIXER_RATE_BYTE) < 0
        || init_mixer(&engine->mixers[1], byte_sets * NB_MATCH_STATES,
        MIXER_RATE_SELECTOR) < 0
        || init_apm(&engine->apms[0], byte_sets) < 0
        || init_apm(&engine->apms[1], NB_STREAMS * PAIR_CONTEXTS) < 0)
        return -1;
    return 0;
}

void free_engine(engine_t *engine)
{
    free(engine->table.slots);
    free(engine->match.positions);
    free(engine->mixers[0].weights);
    free(engine->mixers[1].weights);
    free(engine->apms[0].table);
    free(engine->apms[1].table);
}

void begin_stream(engine_t *engine, buffer_t *history, int stream)
{
    engine->history = history;
    engine->stream = stream;
    reset_match(&engine->match, MATCH_MIN_LENGTHS[stream]);
}

static void select_lines(engine_t *engine, uint32_t salt)
{
    uint32_t hash;

    for (int i = 0; i < NB_CONTEXTS; i++) {
        hash = hash_combine(engine->context.hashes[i], salt);
        engine->lines[i] = find_line(&engine->table, hash);
    }
    engine->nibble = 1;
}

/*
** Codes one byte, most significant bit first, using the contexts the
** current model stored in engine->context. Returns the byte or -1.
*/
int code_byte(engine_t *engine, int byte)
{
    engine->partial = 1;
    engine->bit_position = 0;
    select_lines(engine, 0);
    while (engine->bit_position < 8) {
        if (engine->bit_position == 4)
            select_lines(engine, engine->partial);
        code_engine_bit(engine, (byte >> (7 - engine->bit_position)) & 1);
    }
    byte = engine->partial & 255;
    if (buffer_push(engine->history, byte) < 0)
        return -1;
    update_match(&engine->match, engine->history);
    return byte;
}
