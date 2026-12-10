/*
** EPITECH PROJECT, 2026
** antman
** File description:
** Context models for text, P3 samples and P3 separators
*/

#ifndef MODELS_H_
    #define MODELS_H_

    #include "engine.h"

enum model_constants {
    TEXT_SEED = 0x1000,
    SAMPLE_SEED = 0x2000,
    SEPARATOR_SEED = 0x3000,
    CHANNELS = 3,
    MAX_SAMPLE = 255,
    SEPARATOR_END = '0',
    MAX_DIGITS = 9,
    LOWER_CASE_GAP = 32,
    NON_ASCII = 128
};

typedef struct text_state_s {
    uint32_t word;
    uint32_t previous_word;
} text_state_t;

typedef struct neighbors_s {
    int channel;
    int west;
    int north;
    int north_west;
    int north_east;
    int west_west;
    int north_north;
    int previous;
    int previous_west;
    int previous_north;
    int error_west;
    int error_north;
    int error_north_west;
    int error_north_east;
    int error_previous;
} neighbors_t;

typedef struct image_state_s {
    size_t stride;
    const buffer_t *values;
    const buffer_t *residuals;
} image_state_t;

typedef struct separator_state_s {
    size_t column;
    size_t token;
    size_t line_tokens;
    size_t stride;
    int next_length;
    int position;
} separator_state_t;

typedef struct p3_layout_s {
    const uint8_t *source;
    size_t original_size;
    size_t header_size;
    size_t sample_count;
    size_t stride;
    buffer_t samples;
    buffer_t separators;
} p3_layout_t;

void update_text_state(text_state_t *state, int byte);
void compute_text_context(const text_state_t *state, const buffer_t *history,
    model_context_t *context);

void gather_neighbors(const image_state_t *state, neighbors_t *near);
int clamp_sample(int value);
int compute_sample_context(const image_state_t *state,
    model_context_t *context);

int get_signed_error(int code);
int map_residual(int value, int prediction);
int unmap_residual(int code, int prediction);
int quantize_difference(int difference);
int get_distance(int first, int second);

void compute_separator_context(const separator_state_t *state,
    const buffer_t *history, model_context_t *context);
void start_separator_state(separator_state_t *state,
    const p3_layout_t *layout, const buffer_t *out);
void advance_separator(separator_state_t *state, int byte);

int is_digit(int character);
int read_number(const uint8_t *data, size_t size, size_t *position,
    size_t *value);
int parse_p3_header(const uint8_t *data, size_t size, size_t *end,
    size_t *width);
int tokenize_p3(const buffer_t *input, p3_layout_t *layout);
int read_layout_counts(reader_t *reader, size_t size, p3_layout_t *layout);
void free_layout(p3_layout_t *layout);

int count_digits(int value);
int append_number(buffer_t *out, int value);

int code_text(engine_t *engine, const uint8_t *source, buffer_t *history,
    size_t size);
int code_samples(engine_t *engine, const p3_layout_t *layout,
    const uint8_t *source, buffer_t *values);
int code_separators(engine_t *engine, const p3_layout_t *layout,
    buffer_t *out);

#endif /* !MODELS_H_ */
