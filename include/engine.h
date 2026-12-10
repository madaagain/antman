/*
** EPITECH PROJECT, 2026
** antman
** File description:
** Context mixing engine: binary arithmetic coder, counters, mixers, SSE
*/

#ifndef ENGINE_H_
    #define ENGINE_H_

    #include "buffer.h"

enum engine_constants {
    NB_CONTEXTS = 8,
    MATCH_INPUT = 8,
    BIAS_INPUT = 9,
    NB_INPUTS = 10,
    BIAS_VALUE = 256,
    NB_STREAMS = 3,
    NB_MATCH_STATES = 3,
    LINE_SLOTS = 16,
    COUNTER_LIMIT = 127,
    COUNTER_COUNT_MASK = 1023,
    RATE_TABLE_SIZE = 1024,
    RATE_SCALE = 16384,
    PROBABILITY_SHIFT = 20,
    PROBABILITY_RANGE = 4096,
    PROBABILITY_MAX = 4095,
    STRETCH_MAX = 2047,
    APM_STEPS = 33,
    APM_RATE = 6,
    BYTE_CONTEXTS = 256,
    PAIR_CONTEXTS = 65536,
    MATCH_BUCKETS = 32,
    MATCH_VERIFY = 32,
    MATCH_LONG = 16,
    MATCH_LIMIT = 65535,
    MIN_TABLE_BITS = 12,
    MAX_TABLE_BITS = 20,
    WEIGHT_SHIFT = 16,
    INITIAL_WEIGHT = 16384,
    MIXER_RATE_BYTE = 20,
    MIXER_RATE_SELECTOR = 16
};

enum stream_id {
    STREAM_TEXT = 0,
    STREAM_SAMPLES = 1,
    STREAM_SEPARATORS = 2
};

typedef struct logistic_s {
    int16_t stretch[PROBABILITY_RANGE];
    int32_t rate[RATE_TABLE_SIZE];
} logistic_t;

typedef struct coder_s {
    uint32_t low;
    uint32_t high;
    uint32_t code;
    int failed;
    int training;
    buffer_t *output;
    reader_t *input;
} coder_t;

typedef struct hash_table_s {
    uint32_t *slots;
    uint32_t mask;
} hash_table_t;

typedef struct mixer_s {
    int32_t *weights;
    int32_t *selected;
    int output;
    int rate;
} mixer_t;

typedef struct apm_s {
    uint16_t *table;
    size_t index;
} apm_t;

typedef struct match_s {
    uint32_t *positions;
    uint32_t mask;
    size_t min_length;
    size_t pointer;
    size_t length;
    int predicted;
    int expected;
    uint32_t counters[MATCH_BUCKETS * 2];
    uint32_t *counter;
} match_t;

typedef struct model_context_s {
    uint32_t hashes[NB_CONTEXTS];
    int selector;
    int apm_context;
} model_context_t;

typedef struct engine_s {
    const logistic_t *math;
    coder_t *coder;
    hash_table_t table;
    match_t match;
    mixer_t mixers[2];
    apm_t apms[2];
    model_context_t context;
    uint32_t *lines[NB_CONTEXTS];
    int inputs[NB_INPUTS];
    int stream;
    int partial;
    int nibble;
    int bit_position;
    buffer_t *history;
} engine_t;

int squash(int value);
void init_logistic(logistic_t *math);
void update_counter(uint32_t *counter, int bit, const logistic_t *math);

void init_encoder(coder_t *coder, buffer_t *output);
void init_decoder(coder_t *coder, reader_t *input);
int code_bit(coder_t *coder, int bit, int probability);
int flush_encoder(coder_t *coder);

int compute_table_bits(size_t size);
int init_table(hash_table_t *table, int bits);
uint32_t *find_line(hash_table_t *table, uint32_t hash);

int init_mixer(mixer_t *mixer, size_t nb_sets, int rate);
int compute_mixer(mixer_t *mixer, const int *inputs, size_t set);
void train_mixer(mixer_t *mixer, const int *inputs, int bit);

int init_apm(apm_t *apm, size_t nb_contexts);
int refine_probability(apm_t *apm, int probability, size_t context,
    const logistic_t *math);
void update_apm(apm_t *apm, int bit);

int init_match(match_t *match, int bits);
void reset_match(match_t *match, size_t min_length);
void update_match(match_t *match, const buffer_t *history);
int predict_match(match_t *match, int bit_position, const logistic_t *math);
void learn_match(match_t *match, int bit, const logistic_t *math);
int get_match_state(const match_t *match);

uint32_t hash_combine(uint32_t seed, uint32_t value);
uint32_t hash_tail(const buffer_t *history, size_t length);
uint32_t read_tail(const buffer_t *history, size_t skip);

int init_engine(engine_t *engine, const logistic_t *math, coder_t *coder,
    size_t size);
void free_engine(engine_t *engine);
void begin_stream(engine_t *engine, buffer_t *history, int stream);
int code_byte(engine_t *engine, int byte);
void code_engine_bit(engine_t *engine, int bit);

#endif /* !ENGINE_H_ */
