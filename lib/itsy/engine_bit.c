/*
** EPITECH PROJECT, 2026
** antman
** File description:
** Bit level prediction: context counters, mixing and refinement
*/

#include "engine.h"

static void gather_inputs(engine_t *engine)
{
    const int16_t *stretch = engine->math->stretch;
    uint32_t counter;

    for (int i = 0; i < NB_CONTEXTS; i++) {
        counter = engine->lines[i][engine->nibble];
        engine->inputs[i] = stretch[counter >> PROBABILITY_SHIFT];
    }
    engine->inputs[MATCH_INPUT] = predict_match(&engine->match,
        engine->bit_position, engine->math);
    engine->inputs[BIAS_INPUT] = BIAS_VALUE;
}

static int clamp_probability(int probability)
{
    if (probability < 1)
        return 1;
    if (probability > PROBABILITY_MAX)
        return PROBABILITY_MAX;
    return probability;
}

static int predict_bit(engine_t *engine)
{
    size_t base = (size_t)engine->stream * BYTE_CONTEXTS;
    size_t set = (base + engine->context.selector) * NB_MATCH_STATES
        + get_match_state(&engine->match);
    size_t pair = ((size_t)engine->stream * PAIR_CONTEXTS)
        + ((engine->context.apm_context & 255) << 8) + engine->partial;
    int mixed;
    int first;
    int second;

    gather_inputs(engine);
    mixed = compute_mixer(&engine->mixers[0], engine->inputs,
        base + engine->partial);
    mixed += compute_mixer(&engine->mixers[1], engine->inputs, set);
    mixed = squash(mixed >> 1);
    first = refine_probability(&engine->apms[0], mixed,
        base + engine->partial, engine->math);
    second = refine_probability(&engine->apms[1], mixed, pair,
        engine->math);
    return clamp_probability((mixed + first + second * 2 + 2) >> 2);
}

static void update_bit(engine_t *engine, int bit)
{
    for (int i = 0; i < NB_CONTEXTS; i++)
        update_counter(&engine->lines[i][engine->nibble], bit, engine->math);
    learn_match(&engine->match, bit, engine->math);
    train_mixer(&engine->mixers[0], engine->inputs, bit);
    train_mixer(&engine->mixers[1], engine->inputs, bit);
    update_apm(&engine->apms[0], bit);
    update_apm(&engine->apms[1], bit);
    engine->partial = engine->partial * 2 + bit;
    engine->nibble = engine->nibble * 2 + bit;
    engine->bit_position++;
}

void code_engine_bit(engine_t *engine, int bit)
{
    int probability = predict_bit(engine);

    bit = code_bit(engine->coder, bit, probability);
    update_bit(engine, bit);
}
