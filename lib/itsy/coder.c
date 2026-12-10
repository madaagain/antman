/*
** EPITECH PROJECT, 2026
** antman
** File description:
** Carry-less binary arithmetic coder shared by encoder and decoder
*/

#include "engine.h"

static const uint32_t TOP_BYTE_MASK = 0xff000000;
static const uint32_t FULL_RANGE = 0xffffffff;

static void shift_coder(coder_t *coder)
{
    if (coder->input == NULL && buffer_push(coder->output,
        coder->high >> 24) < 0)
        coder->failed = 1;
    coder->low <<= 8;
    coder->high = (coder->high << 8) | 255;
    if (coder->input != NULL)
        coder->code = (coder->code << 8) | read_padded_byte(coder->input);
}

void init_encoder(coder_t *coder, buffer_t *output)
{
    coder->low = 0;
    coder->high = FULL_RANGE;
    coder->code = 0;
    coder->failed = 0;
    coder->training = 0;
    coder->output = output;
    coder->input = NULL;
}

void init_decoder(coder_t *coder, reader_t *input)
{
    init_encoder(coder, NULL);
    coder->input = input;
    for (int i = 0; i < 4; i++)
        coder->code = (coder->code << 8) | read_padded_byte(input);
}

/*
** Encodes `bit` (or decodes and returns it) given P(bit = 1) on 12 bits.
*/
int code_bit(coder_t *coder, int bit, int probability)
{
    uint32_t range = coder->high - coder->low;
    uint32_t middle = coder->low
        + (uint32_t)(((uint64_t)range * probability) >> 12);

    if (coder->training)
        return bit;
    if (coder->input != NULL)
        bit = coder->code <= middle;
    if (bit)
        coder->high = middle;
    else
        coder->low = middle + 1;
    while (((coder->low ^ coder->high) & TOP_BYTE_MASK) == 0)
        shift_coder(coder);
    return bit;
}

int flush_encoder(coder_t *coder)
{
    if (buffer_push(coder->output, coder->low >> 24) < 0)
        coder->failed = 1;
    return coder->failed ? -1 : 0;
}
