/*
** EPITECH PROJECT, 2026
** antman
** File description:
** Text model: order 0 to 6 contexts plus word unigrams and bigrams
*/

#include "models.h"

static int is_word_byte(int byte)
{
    return (byte >= 'a' && byte <= 'z') || byte >= NON_ASCII;
}

void update_text_state(text_state_t *state, int byte)
{
    if (byte >= 'A' && byte <= 'Z')
        byte += LOWER_CASE_GAP;
    if (is_word_byte(byte)) {
        state->word = hash_combine(state->word, byte);
        return;
    }
    if (state->word != 0) {
        state->previous_word = state->word;
        state->word = 0;
    }
}

void compute_text_context(const text_state_t *state, const buffer_t *history,
    model_context_t *context)
{
    uint32_t recent = read_tail(history, 0);
    uint32_t older = read_tail(history, 4);
    uint32_t *hashes = context->hashes;
    uint32_t word = hash_combine(TEXT_SEED, state->word);

    hashes[0] = TEXT_SEED;
    hashes[1] = hash_combine(TEXT_SEED + 1, recent & 0xff);
    hashes[2] = hash_combine(TEXT_SEED + 2, recent & 0xffff);
    hashes[3] = hash_combine(TEXT_SEED + 3, recent & 0xffffff);
    hashes[4] = hash_combine(TEXT_SEED + 4, recent);
    hashes[5] = hash_combine(hash_combine(TEXT_SEED + 5, recent),
        older & 0xffff);
    hashes[6] = hash_combine(word + 6, recent & 0xff);
    hashes[7] = hash_combine(word + 7, state->previous_word);
    context->selector = recent & 0xff;
    context->apm_context = recent & 0xff;
}
